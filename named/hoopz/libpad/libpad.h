#ifndef LIBPAD_H
#define LIBPAD_H
#include "ee.h"

/* tPadDma occurs in a libpad diagnostic. Other private names are ours.
   guess: The task, configuration and wait fields are named for their uses. The purpose of the reserved bytes is unknown. */
#define PAD_SERVER 0x80000100
enum {
    PAD_PORTS = 2, PAD_SLOTS = 4, PAD_FRAMES = 2, PAD_VERSION = 3, PAD_RPC = 1,
    PAD_DMA_ENTRIES = 16, PAD_BIND_DELAY = 0x10000, PAD_DATA_EMPTY = 0xff, PAD_ACT_BYTES = 6,
    PAD_CLOSE_WAIT = 1, PAD_STATE_COUNT = 8, PAD_REQ_LIMIT = 4,
    PAD_TASK_READ = 1, PAD_CONFIG_QUERY = 1, PAD_CONFIG_READY = 2,
    PAD_MASK_MODEL = 2, PAD_INFO_COUNT = -1,
    PAD_OPEN = 1, PAD_SET_MODE = 6, PAD_DIRECT = 7, PAD_ALIGN = 8,
    PAD_GET_BUTTONS = 9, PAD_PRIORITY = 19, PAD_BUTTONS = 10, PAD_CLOSE = 14, PAD_END = 15, PAD_INIT = 16, PAD_GET_VERSION = 18,
    PAD_CONFIG_ID = 0xf3, PAD_PRESS_MASK = 0x3ffff, PAD_PRESS_ENABLE = 0xfff
};
enum {
    scePadStateExecCmd = 5, scePadStateStable = 6, scePadStateClosed = 99,
    scePadReqStateBusy = 2, scePadInfoModeCurID = 1, scePadInfoModeCurExID,
    scePadInfoModeCurExOffs, scePadInfoModeIdTable
};
enum {
    scePadInfoActFunc = 1, scePadInfoActSub, scePadInfoActSize, scePadInfoActCurr
};

typedef struct {
    u_char data[32];
    u_char reserved[16];
    struct {
        u_char function, sub, size, current;
    } actuator[4];
    struct {
        u_char count, index[3];
    } combination[4];
    u_short modeTable[4];
    int frame, reservedFrame, length;
    u_char modeConfig, modeId, model, correction;
    u_char modeCount, modeOffset, actCount, combCount;
    u_char pad[4];
    u_char state, reqState, task;
    u_char reservedState[6], mask[4], tail[3];
} tPadDma;

typedef union {
    u_long128 quad;
    struct {
        u_int sequence;
        u_char data[16];
    } packet;
} PadOutput;

typedef struct {
    int open, port, slot;
    tPadDma *dma;
    u_int iop;
    u_int reserved[3];
    PadOutput out;
    u_char tail[32];
} PadSlot;

typedef struct {
    int command, port, slot;
    union {
        struct {
            int result;
            u_long128 *addr;
            u_int iop;
        } open;
        struct {
            int result, wait;
        } close;
        struct {
            int result, reserved;
        } init;
        struct {
            u_char data[PAD_ACT_BYTES], pad[2];
            int result;
        } direct;
        struct {
            int mask, result;
        } button;
        struct {
            int offset, lock, result;
        } mode;
        struct {
            int result, first, second;
        } priority;
        int result;
        u_char bytes[116];
    } params;
} PadRpc;

int printf(const char *format, ...);
void SyncDCache(void *start, void *end);

int scePadInit(int mode);
int scePadEnd(void);
int scePadPortOpen(int port, int slot, u_long128 *addr);
int scePadPortClose(int port, int slot);
int scePadGetFrameCount(int port, int slot);
int scePadRead(int port, int slot, u_char *rdata);
int scePadGetState(int port, int slot);
void scePadStateIntToStr(int state, char *dest);
int scePadGetReqState(int port, int slot);
void scePadReqIntToStr(int state, char *dest);
int scePadInfoAct(int port, int slot, int act, int term);
int scePadInfoComb(int port, int slot, int comb, int offs);
int scePadInfoMode(int port, int slot, int term, int offs);
int scePadSetMainMode(int port, int slot, int offs, int lock);
int scePadSetActDirect(int port, int slot, const u_char *data);
int scePadSetActAlign(int port, int slot, const u_char *data);
int scePadInfoPressMode(int port, int slot);
int scePadEnterPressMode(int port, int slot);
int scePadExitPressMode(int port, int slot);

#endif
