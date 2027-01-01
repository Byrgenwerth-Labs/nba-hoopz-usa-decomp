#include "libpad.h"
#include "sifrpc.h"

#define PAD_SERVICE 0x8000010f
#define PAD_SERVICE2 0x8000011f
#define PAD_SLOTS 8
#define PAD_ACTUATORS 6
#define PAD_CMD_INIT 0x100
#define PAD_CMD_OPEN 0x80000100
#define PAD_CMD_INFO_ACT 0x80000102
#define PAD_CMD_INFO_COMB 0x80000103
#define PAD_CMD_INFO_MODE 0x80000104
#define PAD_CMD_SET_MODE 0x80000105
#define PAD_CMD_ACT_DIRECT 0x80000106
#define PAD_CMD_ACT_ALIGN 0x80000107
#define PAD_CMD_GET_BUTTON 0x80000108
#define PAD_CMD_SET_BUTTON 0x80000109
#define PAD_CMD_VREF 0x8000010a
#define PAD_CMD_PORT_MAX 0x8000010b
#define PAD_CMD_SLOT_MAX 0x8000010c
#define PAD_CMD_CLOSE 0x8000010d
#define PAD_CMD_END 0x8000010e

static int isInit = 0;
static sceSifClientData padsif[2] __attribute__((aligned(64)));
static PadPort PadData[2][PAD_SLOTS];
static int buffer[32];

#define PAD_RPC() sceSifCallRpc(&padsif[0], 1, 0, buffer, sizeof(buffer), \
                                buffer, sizeof(buffer), 0, 0)

/* Bind both IOP pad services before starting the driver. */
int scePadInit(int mode)
{
    int delay;
    if (isInit) {
        printf("WARRNING : Already Initialize\n");
        return 1;
    }
    isInit = 1;
    sceSifInitRpc(0);
    for (;;) {
        sceSifBindRpc(&padsif[0], PAD_SERVICE, 0);
        if (padsif[0].serve) {
            break;
        }
        delay = 0x10000;
        while (delay--) {
            /* Wait before retrying. */
        }
    }
    for (;;) {
        sceSifBindRpc(&padsif[1], PAD_SERVICE2, 0);
        if (padsif[1].serve) {
            break;
        }
        delay = 0x10000;
        while (delay--) {
            /* Wait before retrying. */
        }
    }
    return scePadInit2(mode);
}

/* Clear the port table and issue the driver initialization command. */
int scePadInit2(int mode)
{
    int slot;
    for (slot = 0; slot < PAD_SLOTS; slot++) {
        PadData[0][slot].open = 0;
        PadData[0][slot].slot = 0;
        PadData[0][slot].port = 0;
        PadData[1][slot].open = 0;
        PadData[1][slot].slot = 0;
        PadData[1][slot].port = 0;
    }
    buffer[0] = PAD_CMD_INIT;
    if (PAD_RPC() < 0) {
        kprintf("PadPortInit: rpc error\n");
        return 0;
    }
    return buffer[3];
}

/* Shut down the driver and clear the initialization flag on success. */
int scePadEnd(void)
{
    buffer[0] = PAD_CMD_END;
    if (PAD_RPC() < 0) {
        kprintf("PadClose: rpc error\n");
        return 0;
    }
    if (buffer[3] == 1) {
        isInit = 0;
    }
    return buffer[3];
}

/* Initialize two DMA frames and register their address with the driver. */
int scePadPortOpen(int port, int slot, u_long128 *addr)
{
    PadFrame *frame;
    int i;
    if ((u_int)addr & 15) {
        printf("PadPortOpen: addr is not 16 byte align.\n");
        return 0;
    }
    frame = (PadFrame *)addr;
    for (i = 0; i < 2; i++, frame++) {
        frame->frame = 0;
        frame->state = PAD_STATE_FINDCTP1;
        frame->flags = 0;
        memset(frame->data, 0xff, sizeof(frame->data));
        frame->length = 0;
    }
    buffer[0] = PAD_CMD_OPEN;
    buffer[1] = port;
    buffer[2] = slot;
    buffer[4] = (int)addr;
    if (PAD_RPC() < 0) {
        kprintf("PadPortOpen: rpc error\n");
        return 0;
    }
    PadData[port][slot].area = (u_int)addr;
    PadData[port][slot].open = 1;
    return buffer[3];
}

/* Close one controller slot. */
int scePadPortClose(int port, int slot)
{
    buffer[0] = PAD_CMD_CLOSE;
    buffer[1] = port;
    buffer[2] = slot;
    if (PAD_RPC() < 0) {
        kprintf("PadPortClose: rpc error\n");
        return 0;
    }
    return buffer[3];
}

/* Copy the most recent controller report. */
int scePadRead(int port, int slot, u_char *rdata)
{
    PadDma *area = (PadDma *)PadData[port][slot].area;
    int i;
    sceSifWriteBackDCache(area, sizeof(PadDma));
    if (area->buf[0].frame < area->buf[1].frame) {
        i = 1;
    } else {
        i = 0;
    }
    memcpy(rdata, area->buf[i].data, area->buf[i].length);
    return area->buf[i].length;
}

/* Report command execution while a stable controller has a pending request. */
int scePadGetState(int port, int slot)
{
    PadDma *area = (PadDma *)PadData[port][slot].area;
    int i;
    sceSifWriteBackDCache(area, sizeof(PadDma));
    if (area->buf[0].frame < area->buf[1].frame) {
        i = 1;
    } else {
        i = 0;
    }
    if (area->buf[i].state == PAD_STATE_STABLE && scePadGetReqState(port, slot) == PAD_RSTAT_BUSY) {
        return PAD_STATE_EXECCMD;
    }
    return area->buf[i].state;
}

/* Record the request state in the latest frame. */
int scePadSetReqState(int port, int slot, int state)
{
    PadDma *area = (PadDma *)PadData[port][slot].area;
    int i;
    sceSifWriteBackDCache(area, sizeof(PadDma));
    if (area->buf[0].frame < area->buf[1].frame) {
        i = 1;
    } else {
        i = 0;
    }
    area->buf[i].request = state;
    return 1;
}

/* Read the request state of the latest frame. */
int scePadGetReqState(int port, int slot)
{
    PadDma *area = (PadDma *)PadData[port][slot].area;
    int i;
    sceSifWriteBackDCache(area, sizeof(PadDma));
    if (area->buf[0].frame < area->buf[1].frame) {
        i = 1;
    } else {
        i = 0;
    }
    return area->buf[i].request;
}

/* Read the latest frame number. */
int scePadGetFrameCount(int port, int slot)
{
    PadFrame *area = (PadFrame *)PadData[port][slot].area;
    sceSifWriteBackDCache(area, 2 * sizeof(PadFrame));
    area += (area[0].frame < area[1].frame);
    return area->frame;
}

/* Query an actuator property. */
int scePadInfoAct(int port, int slot, int act, int term)
{
    buffer[0] = PAD_CMD_INFO_ACT;
    buffer[1] = port;
    buffer[2] = slot;
    buffer[3] = act;
    buffer[4] = term;
    if (PAD_RPC() < 0) {
        kprintf("PadInfoAct: rpc error\n");
        return 0;
    }
    return buffer[5];
}

/* Query compatible actuator combinations. */
int scePadInfoComb(int port, int slot, int list, int offs)
{
    buffer[0] = PAD_CMD_INFO_COMB;
    buffer[1] = port;
    buffer[2] = slot;
    buffer[3] = list;
    buffer[4] = offs;
    if (PAD_RPC() < 0) {
        kprintf("PadInfoComb: rpc error\n");
        return -1;
    }
    return buffer[5];
}

/* Read a controller mode property. */
int scePadInfoMode(int port, int slot, int term, int offs)
{
    buffer[0] = PAD_CMD_INFO_MODE;
    buffer[1] = port;
    buffer[2] = slot;
    buffer[3] = term;
    buffer[4] = offs;
    if (PAD_RPC() < 0) {
        kprintf("PadInfoMode: rpc error\n");
        return 0;
    }
    return buffer[5];
}

/* Request a new controller mode and lock setting. */
int scePadSetMainMode(int port, int slot, int mode, int lock)
{
    buffer[0] = PAD_CMD_SET_MODE;
    buffer[1] = port;
    buffer[2] = slot;
    buffer[3] = mode;
    buffer[4] = lock;
    if (PAD_RPC() < 0) {
        kprintf("PadSetMainMode: rpc error\n");
        return 0;
    }
    if (buffer[5] == 1) {
        scePadSetReqState(port, slot, PAD_RSTAT_BUSY);
    }
    return buffer[5];
}

/* Send direct actuator values. */
int scePadSetActDirect(int port, int slot, const u_char *data)
{
    int i;
    u_char *dst;
    buffer[0] = PAD_CMD_ACT_DIRECT;
    buffer[1] = port;
    buffer[2] = slot;
    dst = (u_char *)&buffer[3];
    for (i = 0; i < PAD_ACTUATORS; i++) {
        dst[i] = data[i];
    }
    if (PAD_RPC() < 0) {
        kprintf("PadSetActDirect: rpc error\n");
        return 0;
    }
    return buffer[5];
}

/* Set the mapping between commands and actuators. */
int scePadSetActAlign(int port, int slot, const u_char *data)
{
    int i;
    u_char *dst;
    buffer[0] = PAD_CMD_ACT_ALIGN;
    buffer[1] = port;
    buffer[2] = slot;
    dst = (u_char *)&buffer[3];
    for (i = 0; i < PAD_ACTUATORS; i++) {
        dst[i] = data[i];
    }
    if (PAD_RPC() < 0) {
        kprintf("PadSetActAlign: rpc error\n");
        return 0;
    }
    if (buffer[5] == 1) {
        scePadSetReqState(port, slot, PAD_RSTAT_BUSY);
    }
    return buffer[5];
}

/* Read the available button mask. */
int scePadGetButtonMask(int port, int slot)
{
    buffer[0] = PAD_CMD_GET_BUTTON;
    buffer[1] = port;
    buffer[2] = slot;
    if (PAD_RPC() < 0) {
        kprintf("PadGetButtonMask: rpc error\n");
        return 0;
    }
    return buffer[3];
}

/* Select buttons for pressure reporting. */
int scePadSetButtonInfo(int port, int slot, int mask)
{
    buffer[0] = PAD_CMD_SET_BUTTON;
    buffer[1] = port;
    buffer[2] = slot;
    buffer[3] = mask;
    if (PAD_RPC() < 0) {
        kprintf("PadSetButtonInfo: rpc error\n");
        return 0;
    }
    if (buffer[4] == 1) {
        scePadSetReqState(port, slot, PAD_RSTAT_BUSY);
    }
    return buffer[4];
}

/* Check whether the controller exposes all pressure-sensitive buttons. */
int scePadInfoPressMode(int port, int slot)
{
    return scePadGetButtonMask(port, slot) == PAD_FULL_MASK;
}

/* Enable pressure data for all twelve supported buttons. */
int scePadEnterPressMode(int port, int slot)
{
    return scePadSetButtonInfo(port, slot, PAD_PRESS_MASK);
}

/* Disable pressure data. */
int scePadExitPressMode(int port, int slot)
{
    return scePadSetButtonInfo(port, slot, 0);
}

/* Set the twelve pressure reference values. */
int scePadSetVrefParam(int port, int slot, const u_char *data)
{
    buffer[0] = PAD_CMD_VREF;
    buffer[1] = port;
    buffer[2] = slot;
    memcpy(&buffer[3], data, 12);
    if (PAD_RPC() < 0) {
        kprintf("PadSetButtonInfo: rpc error\n");
        return 0;
    }
    if (buffer[7] == 1) {
        scePadSetReqState(port, slot, PAD_RSTAT_BUSY);
    }
    return buffer[7];
}

/* Query the number of controller ports. */
int scePadGetPortMax(void)
{
    buffer[0] = PAD_CMD_PORT_MAX;
    if (PAD_RPC() < 0) {
        kprintf("PadSetButtonInfo: rpc error\n");
        return 0;
    }
    return buffer[3];
}

/* Query the slot count for a port. */
int scePadGetSlotMax(int port)
{
    buffer[0] = PAD_CMD_SLOT_MAX;
    buffer[1] = port;
    if (PAD_RPC() < 0) {
        kprintf("PadSetButtonInfo: rpc error\n");
        return 0;
    }
    return buffer[3];
}
