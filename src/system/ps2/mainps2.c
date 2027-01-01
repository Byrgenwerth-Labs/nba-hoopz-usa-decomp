// mainps2.c -- where the program begins on the PlayStation 2

#include "common.h"

int QuitApp = 0;

/*
================
SYS_Init

Sets the graphics unit, both vector units and the DMA controller back
================
*/
void SYS_Init(void)
{
    sceDevVif0Reset();
    sceDevVif1Reset();
    sceDevVu0Reset();
    sceDevVu1Reset();
    sceGsResetPath();
    sceDmaReset(1);
}

/*
================
PS2_Init

Starts everything of the console that the game needs: timers, the drive, the modules for the second processor, files, pads, memory cards, the GS and sound
================
*/
void PS2_Init(void)
{
    *T0_MODE = 0x83;
    *T1_MODE = 0x80;

    sceSifInitRpc(0);
    sceCdInit(SCECdINIT);
    sceCdMmode(1);
    while (sceSifRebootIop("cdrom0:\\IRX\\IOPRP202.IMG;1") == 0) {
    }
    while (sceSifSyncIop() == 0) {
    }
    sceSifInitRpc(0);
    sceCdInit(SCECdINIT);
    sceCdMmode(1);
    sceFsReset();

    while (sceSifLoadModule("cdrom0:\\IRX\\SIO2MAN.IRX;1", 0, NULL) < 0) {
        printf("Can't load module sio2man\n");
    }
    while (sceSifLoadModule("cdrom0:\\IRX\\MTAPMAN.IRX;1", 0, NULL) < 0) {
        printf("Can't load module mtap\n");
    }
    while (sceSifLoadModule("cdrom0:\\IRX\\PADMAN.IRX;1", 0, NULL) < 0) {
        printf("Can't load module padman\n");
    }
    while (sceSifLoadModule("cdrom0:\\IRX\\MCMAN.IRX;1", 0, NULL) < 0) {
        printf("Can't load module mcman\n");
    }
    while (sceSifLoadModule("cdrom0:\\IRX\\MCSERV.IRX;1", 0, NULL) < 0) {
        printf("Can't load module mcserv\n");
    }
    while (sceSifLoadModule("cdrom0:\\IRX\\LIBSD.IRX;1", 0, NULL) < 0) {
        printf("Can't load module libsd\n");
    }
    while (sceSifLoadModule("cdrom0:\\IRX\\SDRDRV.IRX;1", 0, NULL) < 0) {
        printf("Can't load module sdrdrv\n");
    }
    while (sceSifLoadModule("cdrom0:\\IRX\\MODMIDI.IRX;1", 0, NULL) < 0) {
        printf("Can't load module modmidi\n");
    }
    while (sceSifLoadModule("cdrom0:\\IRX\\MODHSYN.IRX;1", 0, NULL) < 0) {
        printf("Can't load module modhsyn\n");
    }
    while (sceSifLoadModule("cdrom0:\\IRX\\MIDIDRV.IRX;1", 0, NULL) < 0) {
        printf("Can't load module MIDIDRV\n");
    }
    while (sceSifLoadModule("cdrom0:\\IRX\\ADPCMDRV.IRX;1", 0, NULL) < 0) {
        printf("Can't load module ADPCMDRV\n");
    }

    sceCdDiskReady(0);
    sceSifInitIopHeap();
    FS_Init();
    PadInit();
    MemCardInit();
    SYS_Init();
    GS_Init();
    SS_Init();
}

/*
================
main
================
*/
int main(void)
{
    int i;
    unsigned char stack[32768];

    stacktop = (unsigned int) &stack[32760];
    memset(ArcadeSwitches, 0, sizeof(ArcadeSwitches));
    for (i = 0; i < 6; i++) {
        ArcadeSwitches[i].XAxis = ArcadeSwitches[i].YAxis = 128;
    }
    Version();
    PS2_Init();
    nba_main(NULL);
    return 0;
}
