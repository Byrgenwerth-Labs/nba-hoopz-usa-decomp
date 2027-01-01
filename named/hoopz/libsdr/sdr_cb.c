// sdr_cb.c -- dispatch sound server notifications
#include "sifrpc.h"

#define SDR_CALLBACK_ID 0x80000704
extern void (*_sce_sdr_gDMA0CB)(void), (*_sce_sdr_gDMA1CB)(void), (*_sce_sdr_gIRQCB)(void);
extern int (*_sce_sdr_transIntr0Hdr)(int, void *), (*_sce_sdr_transIntr1Hdr)(int, void *);
extern int (*_sce_sdr_spu2IntrHdr)(int, void *);
extern void *_sce_sdr_transIntr0Arg, *_sce_sdr_transIntr1Arg, *_sce_sdr_spu2IntrArg;
/* guess: The 64 bytes before the next DMA buffer may include padding. */
static unsigned char gEECBData[64] __attribute__((aligned(64)));
void sceSifRpcLoop(sceSifQueueData *queue);
static void *_sdrCB(int function, int *data, int size);

static void _sdrCBThread(void *arg);
int sceSdRemote(int, int, ...);

#define SDR_CALL 1
#define SDR_CB_INIT 0xe620

/* Clear the sound callbacks and start the EE receiver thread. */
int sceSdRemoteCallbackInit(int priority)
{
    static u_char stack[4096] __attribute__((aligned(16)));
    struct ThreadParam param;

    _sce_sdr_gDMA0CB = 0;
    _sce_sdr_gDMA1CB = 0;
    _sce_sdr_gIRQCB = 0;
    _sce_sdr_transIntr0Hdr = 0;
    _sce_sdr_transIntr1Hdr = 0;
    _sce_sdr_spu2IntrHdr = 0;
    _sce_sdr_transIntr0Arg = 0;
    _sce_sdr_transIntr1Arg = 0;
    _sce_sdr_spu2IntrArg = 0;
    sceSdRemote(SDR_CALL, SDR_CB_INIT);
    param.entry = _sdrCBThread;
    param.stack = stack;
    param.stackSize = sizeof(stack);
    param.initPriority = priority;
    param.gpReg = &_gp;
    /* guess: the thread ID is kept in the option word across StartThread. */
    param.option = CreateThread(&param);
    if (StartThread(param.option, 0) < 0) {
        printf("Can't start thread for streaming.\n");
        return -1;
    }
    return param.option;
}

/* Register the sound service on this thread's queue. */
static void _sdrCBThread(void *arg)
{
    sceSifQueueData queue;
    sceSifServeData server;

    sceSifInitRpc(0);
    sceSifSetRpcQueue(&queue, GetThreadId());
    sceSifRegisterRpc(&server, SDR_CALLBACK_ID, _sdrCB, gEECBData, 0, 0, &queue);
    sceSifRpcLoop(&queue);
}

/* Dispatch the two DMA channels and the SPU interrupt, with or without context. */
static void *_sdrCB(int function, int *data, int size)
{
    switch (data[0]) {
    case 1:
        if (_sce_sdr_gDMA0CB) {
            _sce_sdr_gDMA0CB();
        }
        break;
    case 2:
        if (_sce_sdr_gDMA1CB) {
            _sce_sdr_gDMA1CB();
        }
        break;
    case 3:
        if (_sce_sdr_gIRQCB) {
            _sce_sdr_gIRQCB();
        }
        break;
    case 11:
        if (_sce_sdr_transIntr0Hdr) {
            _sce_sdr_transIntr0Hdr(0, _sce_sdr_transIntr0Arg);
        }
        break;
    case 12:
        if (_sce_sdr_transIntr1Hdr) {
            _sce_sdr_transIntr1Hdr(1, _sce_sdr_transIntr1Arg);
        }
        break;
    case 13:
        if (_sce_sdr_spu2IntrHdr) {
            _sce_sdr_spu2IntrHdr(data[1], _sce_sdr_spu2IntrArg);
        }
        break;
    }
    return 0;
}
