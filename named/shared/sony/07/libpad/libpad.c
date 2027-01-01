#include "libpad.h"

static char __ps2_libinfo__[16] = "PsIIlibpad  2100";

static int isInit = 0;
static char *PadStateStr[] = {
    "DISCONNECT", "", "FINDCTP1", "", "", "EXECCMD", "STABLE", "ERROR"
};
static char *ReqStateStr[] = { "COMPLETE", "FAILED", "BUSY" };
static sceSifClientData padsif[2];
static PadSlot PadData[PAD_PORTS][PAD_SLOTS];
static PadRpc buffer DMA_ALIGN;

static int scePadInit2(int mode);
static int scePadGetModVersion(void);

/* Advance the outgoing packet sequence and queue a 20-byte SIF transfer. */
static void _send_to_iop(int port, int slot)
{
    /* Guess from the 256 bytes below saved ra. Only one transfer is sent. */
    sceSifDmaData transfer[PAD_DMA_ENTRIES];
    PadOutput *out = &PadData[port][slot].out;

    transfer[0].data = (u_int)&out->packet;
    transfer[0].addr = PadData[port][slot].iop;
    transfer[0].size = sizeof(out->packet);
    transfer[0].mode = 0;
    out->packet.sequence++;
    if (!sceSifSetDma(transfer, 1)) {
        kprintf("libpad: sceSifSetDma faild\n");
    }
}

/* Bind both servers and require the same major version as PADMAN. */
int scePadInit(int mode)
{
    int delay, version;

    isInit = 1;
    for (;;) {
        sceSifBindRpc(&padsif[0], PAD_SERVER, 0);
        if (padsif[0].serve) {
            break;
        }
        for (delay = PAD_BIND_DELAY; delay--;) {
            /* Wait for the primary server. */
        }
    }
    for (;;) {
        sceSifBindRpc(&padsif[1], PAD_SERVER + 1, 0);
        if (padsif[1].serve) {
            break;
        }
        for (delay = PAD_BIND_DELAY; delay--;) {
            /* Wait for the second server. */
        }
    }
    version = scePadGetModVersion();
    if ((version >> 8) != PAD_VERSION) {
        kprintf("libpad: Module version mismatch ");
        kprintf("[libpad.a = %d.%d, padman.irx = %d.%d]\n",
                PAD_VERSION, 0, version >> 8, version & 255);
        return 0;
    }
    return scePadInit2(mode);
}

/* Clear the slot records on both ports and initialize the pad service. */
static int scePadInit2(int mode)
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
    buffer.command = PAD_INIT;
    buffer.params.init.reserved = 0;
    if (sceSifCallRpc(&padsif[0], PAD_RPC, 0, &buffer, sizeof(buffer),
                      &buffer, sizeof(buffer), 0, 0) < 0) {
        return 0;
    }
    return buffer.params.init.result;
}

/* Close the driver and clear the initialization flag on success. */
int scePadEnd(void)
{
    buffer.command = PAD_END;
    if (sceSifCallRpc(&padsif[0], PAD_RPC, 0, &buffer, sizeof(buffer),
                      &buffer, sizeof(buffer), 0, 0) < 0) {
        return 0;
    }
    if (buffer.params.result == 1) {
        isInit = 0;
    }
    return buffer.params.result;
}

/* Initialize both DMA frames and register their address with PADMAN. */
int scePadPortOpen(int port, int slot, u_long128 *addr)
{
    tPadDma *frames;
    tPadDma *current;
    int i;

    if ((u_int)addr & (EE_DMA_LINE - 1)) {
        kprintf("libpad: buffer addr is not 64 byte align. %08x\n", addr);
        return 0;
    }
    if (PadData[port][slot].open == 1) {
        kprintf("libpad: pad port is already open [%d][%d]\n", port, slot);
        return 0;
    }
    frames = (tPadDma *)addr;
    current = frames;
    for (i = 0; i < PAD_FRAMES; i++, current++) {
        current->frame = 0;
        current->state = scePadStateExecCmd;
        current->reqState = scePadReqStateBusy;
        current->correction = 0;
        memset(current->data, PAD_DATA_EMPTY, sizeof(current->data));
        current->length = 0;
    }
    buffer.command = PAD_OPEN;
    buffer.port = port;
    buffer.slot = slot;
    buffer.params.open.addr = addr;
    if (sceSifCallRpc(&padsif[0], PAD_RPC, 0, &buffer, sizeof(buffer),
                      &buffer, sizeof(buffer), 0, 0) < 0) {
        return 0;
    }
    PadData[port][slot].iop = buffer.params.open.iop;
    PadData[port][slot].out.quad = 0;
    PadData[port][slot].dma = frames;
    PadData[port][slot].open = 1;
    return buffer.params.open.result;
}

/* Close an open slot and clear its local flag after the RPC. */
int scePadPortClose(int port, int slot)
{
    if (!PadData[port][slot].open) {
        return 0;
    }
    buffer.command = PAD_CLOSE;
    buffer.port = port;
    buffer.slot = slot;
    buffer.params.close.wait = PAD_CLOSE_WAIT;
    if (sceSifCallRpc(&padsif[0], PAD_RPC, 0, &buffer, sizeof(buffer),
                      &buffer, sizeof(buffer), 0, 0) < 0) {
        return 0;
    }
    PadData[port][slot].open = 0;
    return buffer.params.close.result;
}

/* Synchronize both DMA buffers and select the newer frame. */
static tPadDma *scePadGetDmaStr(int port, int slot)
{
    tPadDma *frames = PadData[port][slot].dma;
    int index = 0;

    SyncDCache(frames, frames + PAD_FRAMES);
    if (frames[0].frame < frames[1].frame) {
        index = 1;
    }
    return &frames[index];
}

/* Return the newest DMA frame number. */
int scePadGetFrameCount(int port, int slot)
{
    tPadDma *frame;

    if (!PadData[port][slot].open) {
        return 0;
    }
    frame = scePadGetDmaStr(port, slot);
    return frame->frame;
}

/* Copy the most recent pad report and return its length. */
int scePadRead(int port, int slot, u_char *rdata)
{
    tPadDma *frame;

    if (!PadData[port][slot].open) {
        return 0;
    }
    frame = scePadGetDmaStr(port, slot);
    memcpy(rdata, frame->data, frame->length);
    return frame->length;
}

/* Report a stable pad as executing while a request is pending. */
int scePadGetState(int port, int slot)
{
    tPadDma *frame;

    if (!PadData[port][slot].open) {
        return scePadStateClosed;
    }
    frame = scePadGetDmaStr(port, slot);
    if (frame->state != scePadStateStable) {
        return frame->state;
    }
    if (frame->reqState == scePadReqStateBusy) {
        return scePadStateExecCmd;
    }
    return frame->state;
}

/* Look up the text for a pad state. */
void scePadStateIntToStr(int state, char *dest)
{
    if ((u_int)state < PAD_STATE_COUNT) {
        strcpy(dest, PadStateStr[state]);
    } else {
        strcpy(dest, "");
    }
}

/* Update request status in the current frame. */
static int scePadSetReqState(int port, int slot, int state)
{
    tPadDma *frame;

    if (!PadData[port][slot].open) {
        return 0;
    }
    frame = scePadGetDmaStr(port, slot);
    frame->reqState = state;
    return 1;
}

/* Read the current request status. */
int scePadGetReqState(int port, int slot)
{
    tPadDma *frame;

    if (!PadData[port][slot].open) {
        return 0;
    }
    frame = scePadGetDmaStr(port, slot);
    return frame->reqState;
}

/* Convert a request status to the corresponding message. */
void scePadReqIntToStr(int state, char *dest)
{
    /* The binary accepts 3 too, despite the three-entry table. */
    if ((u_int)state < PAD_REQ_LIMIT) {
        strcpy(dest, ReqStateStr[state]);
    } else {
        strcpy(dest, "");
    }
}

/* Query the actuator count or one actuator attribute. */
int scePadInfoAct(int port, int slot, int act, int term)
{
    tPadDma *frame;

    if (!PadData[port][slot].open) {
        return 0;
    }
    frame = scePadGetDmaStr(port, slot);
    if (frame->task != PAD_TASK_READ || frame->modeConfig < PAD_CONFIG_READY) {
        return 0;
    }
    if (act >= frame->actCount) {
        return 0;
    }
    if (act == PAD_INFO_COUNT) {
        return frame->actCount;
    }
    switch (term) {
    case scePadInfoActFunc:
        return frame->actuator[act].function;
    case scePadInfoActSub:
        return frame->actuator[act].sub;
    case scePadInfoActSize:
        return frame->actuator[act].size;
    case scePadInfoActCurr:
        return frame->actuator[act].current;
    }
    return 0;
}

/* Query actuator combinations, their sizes or their members. */
int scePadInfoComb(int port, int slot, int comb, int offs)
{
    tPadDma *frame;

    if (!PadData[port][slot].open) {
        return 0;
    }
    frame = scePadGetDmaStr(port, slot);
    if (frame->task != PAD_TASK_READ || frame->modeConfig < PAD_CONFIG_READY) {
        return 0;
    }
    if (comb == PAD_INFO_COUNT) {
        return frame->combCount;
    }
    if (comb >= frame->combCount) {
        return 0;
    }
    switch (offs) {
    case PAD_INFO_COUNT:
        return frame->combination[comb].count;
    case 0:
        return frame->combination[comb].index[0];
    case 1:
        return frame->combination[comb].index[1];
    case 2:
        return frame->combination[comb].index[2];
    }
    return 0;
}

/* Read the current mode or a supported mode ID. */
int scePadInfoMode(int port, int slot, int term, int offs)
{
    tPadDma *frame;

    if (!PadData[port][slot].open) {
        return 0;
    }
    frame = scePadGetDmaStr(port, slot);
    if (frame->task != PAD_TASK_READ || frame->reqState == scePadReqStateBusy) {
        return 0;
    }
    switch (term) {
    case scePadInfoModeCurID:
        if (frame->modeId != PAD_CONFIG_ID) {
            return frame->modeId >> 4;
        }
        break;
    case scePadInfoModeCurExID:
        if (frame->modeConfig != PAD_CONFIG_QUERY) {
            return frame->modeTable[frame->modeOffset];
        }
        break;
    case scePadInfoModeCurExOffs:
        if (frame->modeConfig != PAD_CONFIG_QUERY) {
            return frame->modeOffset;
        }
        break;
    case scePadInfoModeIdTable:
        if (frame->modeConfig != PAD_CONFIG_QUERY) {
            if (offs == PAD_INFO_COUNT) {
                return frame->modeCount;
            }
            if (offs < frame->modeCount) {
                return frame->modeTable[offs];
            }
        }
        break;
    }
    return 0;
}

/* Select a main mode and its lock setting. */
int scePadSetMainMode(int port, int slot, int offs, int lock)
{
    PadRpc *request = &buffer;

    request->command = PAD_SET_MODE;
    request->port = port;
    request->slot = slot;
    request->params.mode.offset = offs;
    request->params.mode.lock = lock;
    if (sceSifCallRpc(&padsif[0], PAD_RPC, 0, request, sizeof(*request),
                      request, sizeof(*request), 0, 0) < 0) {
        return 0;
    }
    if (request->params.mode.result == 1) {
        scePadSetReqState(port, slot, scePadReqStateBusy);
    }
    return request->params.mode.result;
}

/* Send the six direct actuator bytes. */
int scePadSetActDirect(int port, int slot, const u_char *data)
{
    int i;
    PadRpc *request = &buffer;

    request->command = PAD_DIRECT;
    request->port = port;
    request->slot = slot;
    for (i = 0; i < PAD_ACT_BYTES; i++) {
        request->params.direct.data[i] = data[i];
    }
    if (sceSifCallRpc(&padsif[0], PAD_RPC, 0, request, sizeof(*request),
                      request, sizeof(*request), 0, 0) < 0) {
        return 0;
    }
    return request->params.direct.result;
}

/* Configure the actuator mapping and mark the request busy. */
int scePadSetActAlign(int port, int slot, const u_char *data)
{
    int i;
    PadRpc *request = &buffer;

    request->command = PAD_ALIGN;
    request->port = port;
    request->slot = slot;
    for (i = 0; i < PAD_ACT_BYTES; i++) {
        request->params.direct.data[i] = data[i];
    }
    if (sceSifCallRpc(&padsif[0], PAD_RPC, 0, request, sizeof(*request),
                      request, sizeof(*request), 0, 0) < 0) {
        return 0;
    }
    if (request->params.direct.result == 1) {
        scePadSetReqState(port, slot, scePadReqStateBusy);
    }
    return request->params.direct.result;
}

/* Assemble the four mask bytes with the EE's 64-bit shifts and return
   the low word. The mask starts at an unaligned address in tPadDma. */
static int scePadGetButtonMask(int port, int slot)
{
    tPadDma *frame;

    if (!PadData[port][slot].open) {
        return 0;
    }
    frame = scePadGetDmaStr(port, slot);
    if (frame->task != PAD_TASK_READ) {
        return 0;
    }
    if (frame->modeConfig < PAD_CONFIG_READY || frame->model < PAD_MASK_MODEL) {
        return 0;
    }
    return frame->mask[0] + ((u_long)frame->mask[1] << 8)
         + ((u_long)frame->mask[2] << 16) + ((u_long)frame->mask[3] << 24);
}

/* Submit a button mask and mark a successful request busy. */
static int scePadSetButtonInfo(int port, int slot, int mask)
{
    buffer.command = PAD_BUTTONS;
    buffer.port = port;
    buffer.slot = slot;
    buffer.params.button.mask = mask;
    if (sceSifCallRpc(&padsif[0], PAD_RPC, 0, &buffer, sizeof(buffer),
                      &buffer, sizeof(buffer), 0, 0) < 0) {
        return 0;
    }
    if (buffer.params.button.result == 1) {
        scePadSetReqState(port, slot, scePadReqStateBusy);
    }
    return buffer.params.button.result;
}

/* Test for full pressure support. */
int scePadInfoPressMode(int port, int slot)
{
    if (!PadData[port][slot].open) {
        return 0;
    }
    return scePadGetButtonMask(port, slot) == PAD_PRESS_MASK;
}

/* Enable pressure reports. */
int scePadEnterPressMode(int port, int slot)
{
    if (!PadData[port][slot].open) {
        return 0;
    }
    return scePadSetButtonInfo(port, slot, PAD_PRESS_ENABLE);
}

/* Disable pressure reports. */
int scePadExitPressMode(int port, int slot)
{
    if (!PadData[port][slot].open) {
        return 0;
    }
    return scePadSetButtonInfo(port, slot, 0);
}

/* Ask PADMAN for its module version. */
static int scePadGetModVersion(void)
{
    buffer.command = PAD_GET_VERSION;
    if (sceSifCallRpc(&padsif[0], PAD_RPC, 0, &buffer, sizeof(buffer),
                      &buffer, sizeof(buffer), 0, 0) < 0) {
        return 0;
    }
    return buffer.params.result;
}
