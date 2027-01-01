// adpcmrpc.c -- sends commands to the program on the I/O processor that plays sound from the disc (after Sony's sample code)

#include "common.h"

static unsigned int sbuf[16];
static sceSifClientData cd;

/*
================
ADPCMDRV_RPCinit

Connects to the driver, and waits until it is there. Returns 0, or -1 when that fails.
================
*/
int ADPCMDRV_RPCinit(void)
{
    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&cd, 0x12345678, 0) < 0) {
            printf("error: sceSifBindRpc \n");
            return -1;
        }
        if (cd.serve != 0) {
            break;
        }
    }
    return 0;
}

/*
================
ADPCMDRV_RPC

Sends a command to the driver, and returns the first number of its answer
================
*/
int ADPCMDRV_RPC(int command, int data)
{
    sbuf[0] = data;
    sceSifCallRpc(&cd, command, 0, sbuf, 16, sbuf, 64, NULL, NULL);
    return sbuf[0];
}
