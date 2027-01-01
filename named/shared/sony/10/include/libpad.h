#ifndef LIBPAD_H
#define LIBPAD_H
#include "ee.h"

/* Names of the private frame, DMA buffer, and port records are ours. */
typedef struct {
    u_int frame;
    u_char state, request;
    u_short flags;
    u_char data[32];
    int length;
    u_char reserved[84];
} PadFrame;

typedef struct {
    PadFrame buf[2];
} PadDma;

typedef struct {
    int open;
    int port, slot;  /* guess */
    u_int area;
} PadPort;

#define PAD_STATE_FINDCTP1 2
#define PAD_STATE_EXECCMD 5
#define PAD_STATE_STABLE 6
#define PAD_RSTAT_BUSY 2
#define PAD_FULL_MASK 0x3ffff
#define PAD_PRESS_MASK 0xfff
int scePadInit2(int mode);
int scePadGetReqState(int port, int slot);
#endif
