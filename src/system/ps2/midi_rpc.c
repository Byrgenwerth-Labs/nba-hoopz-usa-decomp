// midi_rpc.c -- sends commands to the program on the I/O processor that plays the music (after Sony's sample code)

#include "common.h"

static u_int sbuff[16];
static sceSifClientData gCd;
static sceSifDmaData transData;

/*
================
MIDIDRV_Init

Connects to the driver, and waits until it is there
================
*/
void MIDIDRV_Init(void)
{
    int i;

    sceSifInitRpc(0);
    while (1) {
        i = sceSifBindRpc(&gCd, 0x12345679, 0);
        if (i < 0) {
            printf("error: sceSifBindRpc \n");
            while (1) {
            }
        }
        i = 10000;
        while (i--) {
        }
        if (gCd.serve != 0) {
            break;
        }
    }
}

/*
================
MIDIDRV

Sends a command to the driver. The bit 0x1000 says that data is the address of 64 bytes, 0x8000 that an answer comes back. Returns its first number.
================
*/
int MIDIDRV(int command, int data)
{
    int rsize = 0;

    if (command & 0x8000) {
        rsize = 64;
    }
    if (command & 0x1000) {
        sceSifCallRpc(&gCd, command, 0, (void *) data, 64, sbuff, rsize, NULL, NULL);
    } else {
        sbuff[0] = data;
        sceSifCallRpc(&gCd, command, 0, sbuff, 16, sbuff, rsize, NULL, NULL);
    }
    return sbuff[0];
}

/*
================
MIDIDRVTransToIOP

Copies data into the memory of the I/O processor, and waits for the end. Returns 0, or -1 when it could not start.
================
*/
int MIDIDRVTransToIOP(void *iopAddr, void *eeAddr, int size)
{
    unsigned int did;

    transData.data = (u_int) eeAddr;
    transData.addr = (u_int) iopAddr;
    transData.size = size;
    transData.mode = 0;
    FlushCache(WRITEBACK_DCACHE);
    did = sceSifSetDma(&transData, 1);
    while (sceSifDmaStat(did) >= 0) {
    }
    return did ? 0 : -1;
}
