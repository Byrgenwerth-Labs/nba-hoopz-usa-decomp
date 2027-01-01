#include "sifcmd.h"

static int _cmd_init_check = 0;
static u_char _pckt_buffer[SIF_RECV_BYTES] DMA_ALIGN;
static u_char _send_buffer[SIF_SEND_BYTES] DMA_ALIGN;
static sceSifCmdCSData _csdata;
static int sif0_handleid;
static SifCmdTable _data_table;
static sceSifCmdData _sys_buffer[SIF_COMMANDS] DMA_ALIGN;
static u_int soft_reg[SIF_REGS];

static int _sceSifCmdIntrHdlr(int channel);

/* Update the software register selected by the IOP. */
static void _set_sreg(void *send, void *local)
{
    sceSifCmdSRData *packet = send;
    SifCmdTable *table = local;
    table->reg[packet->rno] = packet->value;
}

/* Record the remote command buffer. */
static void _change_addr(void *send, void *local)
{
    sceSifCmdCSData *packet = send;
    SifCmdTable *table = local;
    table->iop = packet->newaddr;
}

/* Read an EE-side SIF software register. */
int sceSifGetSreg(int rno)
{
    return soft_reg[rno];
}

/* Update an EE-side SIF software register and return its new value. */
u_int sceSifSetSreg(int rno, u_int value)
{
    soft_reg[rno] = value;
    return value;
}

/* Return the command table shared by the SIF handlers. */
void *sceSifGetDataTable(void)
{
    return &_data_table;
}

/* Install SIF0 command dispatch and exchange receive addresses with the IOP.
   Assembly checks COP0 Status and accesses the DMA control registers. */
void sceSifInitCmd(void)
{
    int i;

    DI();
    if (!_cmd_init_check) {
        _cmd_init_check = 1;
        _data_table.packet = UNCACHED(_pckt_buffer);
        _data_table.send = UNCACHED(_send_buffer);
        _data_table.iop = 0;
        _data_table.sys = _sys_buffer;
        _data_table.sysSize = SIF_COMMANDS;
        _data_table.user = 0;
        _data_table.userSize = 0;
        _data_table.reg = soft_reg;
        for (i = 0; i < SIF_COMMANDS; i++) {
            _sys_buffer[i].func = 0;
            _sys_buffer[i].data = 0;
        }
        for (i = SIF_REGS - 1; i >= 0; i--) {
            soft_reg[i] = 0;
        }
        _sys_buffer[SIF_CHANGE_ADDR_ID].func = _change_addr;
        _sys_buffer[SIF_CHANGE_ADDR_ID].data = &_data_table;
        _sys_buffer[SIF_SET_SREG_ID].func = _set_sreg;
        _sys_buffer[SIF_SET_SREG_ID].data = &_data_table;
        i = SIF0_IRQ;
        EI();
        FlushCache(WRITEBACK_DCACHE);
        if (READ_DMA(D_STAT) & i) {
            ACK_DMA(i);
        }
        if (!(READ_DMA(D5_CHCR) & DMA_START)) {
            sceSifSetDChain();
        }
        sif0_handleid = AddDmacHandler(DMAC_SIF0, _sceSifCmdIntrHdlr, 0);
        EnableDmac(DMAC_SIF0);
        _data_table.iop = (void *)sceSifGetReg(SIF_CMDADDR);
        if (_data_table.iop) {
            _csdata.newaddr = _pckt_buffer;
            sceSifSendCmd(SIF_CHANGE_ADDR, &_csdata, sizeof(_csdata), 0, 0, 0);
        } else {
            while (!(sceSifGetReg(SIF_SMFLAG) & SIF_READY)) {
                /* Wait for the IOP receive buffer. */
            }
            _data_table.iop = (void *)sceSifGetReg(SIF_SMADDR);
            sceSifSetReg(SIF_CMDADDR, (u_int)_data_table.iop);
            sceSifSetReg(SIF_CMDTABLE, (u_int)&_data_table);
            _csdata.newaddr = _pckt_buffer;
            _csdata.chdr.opt = 0;
            sceSifSendCmd(SIF_INIT_CMD, &_csdata, sizeof(_csdata), 0, 0, 0);
        }
    } else {
        EI();
    }
}

/* Unhook SIF0 and allow another initialization. */
void sceSifExitCmd(void)
{
    DisableDmac(DMAC_SIF0);
    RemoveDmacHandler(DMAC_SIF0, sif0_handleid);
    _cmd_init_check = 0;
}

/* Replace the application table and return its previous base. */
sceSifCmdData *sceSifSetCmdBuffer(sceSifCmdData *buffer, int size)
{
    sceSifCmdData *old = _data_table.user;
    _data_table.user = buffer;
    _data_table.userSize = size;
    return old;
}

/* Replace the system table and return its previous base. */
sceSifCmdData *sceSifSetSysCmdBuffer(sceSifCmdData *buffer, int size)
{
    sceSifCmdData *old = _data_table.sys;
    _data_table.sys = buffer;
    _data_table.sysSize = size;
    return old;
}

/* Install a handler in the system or user command table. */
void sceSifAddCmdHandler(u_int command, sceSifCmdHandler handler, void *data)
{
    if (command & SIF_SYSTEM) {
        _data_table.sys[command & ~SIF_SYSTEM].func = handler;
        _data_table.sys[command & ~SIF_SYSTEM].data = data;
    } else {
        _data_table.user[command].func = handler;
        _data_table.user[command].data = data;
    }
}

/* Disable dispatch for one command. */
void sceSifRemoveCmdHandler(u_int command)
{
    if (command & SIF_SYSTEM) {
        _data_table.sys[command & ~SIF_SYSTEM].func = 0;
    } else {
        _data_table.user[command].func = 0;
    }
}

/* Queue the optional payload before the interrupt-generating command. */
static u_int _sceSifSendCmd(u_int command, u_int mode, void *packet, int size,
                           void *from, void *to, int length)
{
    sceSifDmaData dma[2];
    sceSifCmdHdr *hdr = packet;
    int n;

    if (size < (int)sizeof(*hdr) || size > SIF_MAX_PACKET) {
        return 0;
    }
    n = 0;
    if (length > 0) {
        dma[n].data = (u_int)from;
        dma[n].addr = (u_int)to;
        dma[n].size = length;
        dma[n].mode = 0;
        hdr->dsize = length;
        hdr->daddr = (u_int)to;
        n++;
        if (mode & SIF_SEND_WBACK) {
            sceSifWriteBackDCache(from, length);
        }
    } else {
        hdr->dsize = 0;
        hdr->daddr = 0;
    }
    dma[n].data = (u_int)packet;
    dma[n].addr = (u_int)_data_table.iop;
    dma[n].size = size;
    hdr->psize = size;
    hdr->fcode = command;
    dma[n].mode = SIF_DMA_CMD;
    n++;
    sceSifWriteBackDCache(packet, size);
    if (mode & SIF_SEND_INTR) {
        return isceSifSetDma(dma, n);
    }
    return sceSifSetDma(dma, n);
}

/* Send a command from a thread. */
u_int sceSifSendCmd(u_int command, void *packet, int size, void *from, void *to, int length)
{
    return _sceSifSendCmd(command, 0, packet, size, from, to, length);
}

/* Send a command from interrupt context. */
u_int isceSifSendCmd(u_int command, void *packet, int size, void *from, void *to, int length)
{
    return _sceSifSendCmd(command, SIF_SEND_INTR, packet, size, from, to, length);
}

/* Acknowledge the packet, restart DMA and call its handler on a local copy.
   Assembly enables interrupts and synchronizes on interrupt exit. */
static int _sceSifCmdIntrHdlr(int channel)
{
    SifCmdPacket packet;
    SifCmdTable *commands = &_data_table;
    SifCmdPacket *incoming;
    sceSifCmdHandler handler;
    u_long128 *src;
    int size, count, i;

    EI();
    incoming = commands->packet;
    size = incoming->hdr.psize;
    if (!size) {
        return 0;
    }
    count = (size + EE_QWORD - 1) / EE_QWORD;
    incoming->hdr.psize = 0;
    src = incoming->words;
    for (i = 0; i < count; i++) {
        packet.words[i] = *src++;
    }
    isceSifSetDChain();
    if (packet.hdr.fcode & SIF_SYSTEM) {
        i = packet.hdr.fcode & ~SIF_SYSTEM;
        if (i < commands->sysSize && (handler = commands->sys[i].func)) {
            handler(&packet, commands->sys[i].data);
        }
    } else {
        i = packet.hdr.fcode;
        if (i < commands->userSize && (handler = commands->user[i].func)) {
            handler(&packet, commands->user[i].data);
        }
    }
    __asm__("sync\nei");
    return 0;
}
