// movmain.c -- plays a film: the main thread reads, a second one decodes, the vertical blank shows (after Sony's sample code)

#include "common.h"
#include "system/ps2/mov/defs.h"

static int readMpeg(VideoDec *vd, ReadBuf *rb, StrFile *file);
static void initAll(char *bsfilename);
static void termAll(void);
static void defMain(void);
static u_int movie(char *name);
static int isAudioOK(void);

int isWithAudio = 1;
char *commandname = NULL;
char *VERSION = "1.2";
char *movies[] = { "PAD", "MDWY", "EURO", "INTRO", "END" };
VoBuf voBuf;
static VoData voBufData[2];
static VoTag voBufTag[2];
static u_long128 viBufTag[257];
static u_char mpegWork[1868288];
static char defStack[2048];
ReadBuf readBuf;
static u_char audioBuff[49152];
static u_long128 viBufData[32768];
static char videoDecStack[16384];
static TimeStamp timeStamp[512];
int videoDecTh;
int defaultTh;
StrFile infile;
VideoDec videoDec;
AudioDec audioDec;
int frd;
u_int controller_val;
sceGsDBuff db;
char name[32];

/*
================
vramclear

Makes both pictures black
================
*/
void vramclear(void)
{
    clearGsMem(0, 0, 0, 640, 960);
    sceGsSyncV(0);
    clearGsMem(0, 0, 0, 640, 960);
    sceGsSyncV(0);
}

/*
================
movmain

Plays the film movflag of the table
================
*/
int movmain(void)
{
    clearGsMem(0, 0, 0, 640, 960);
    sceGsSyncV(0);
    clearGsMem(0, 0, 0, 640, 960);
    sceGsSyncV(0);
    sceGsResetPath();
    sceDmaReset(1);
    sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_NTSC, 1);
    sceGsSetDefDBuff(&db, 0, 640, 240, 0, 0, 1);
    FlushCache(WRITEBACK_DCACHE);
    sprintf(name, "cdrom0:\\%s.PSS;1", movies[movflag]);
    movie(name);
    clearGsMem(0, 0, 0, 640, 960);
    sceGsSyncV(0);
    clearGsMem(0, 0, 0, 640, 960);
    sceGsSyncV(0);
    return 0;
}

int padquit = 0;                                           // a player has ended the film

/*
================
movie

Plays a film from its beginning to its end. Returns 0.
================
*/
static u_int movie(char *name)
{
    static int count = 0;

    printf("========================== decode MPEG2 ============= %d ===========\n", count++);
    initAll(name);
    readMpeg(&videoDec, &readBuf, &infile);
    termAll();
    return 0;
}

/*
================
switchThread

Lets the next thread of the same priority run
================
*/
void switchThread(void)
{
    RotateThreadReadyQueue(0);
}

/*
================
initAll

Prepares the decoder, the sound, the buffers and the two threads of the film, and opens its file
================
*/
static void initAll(char *bsfilename)
{
    struct ThreadParam th_param;

    *D_CTRL |= 3;
    *D_STAT = 4;

    readBufCreate(&readBuf);

    sceMpegInit();
    videoDecCreate(&videoDec, mpegWork, sizeof(mpegWork), viBufData, viBufTag, 256, timeStamp, 512);

    sceSdRemoteInit();
    sceSdRemote(1, 0x8000, 0);
    audioDecCreate(&audioDec, audioBuff, sizeof(audioBuff), 0x6000);

    videoDecSetStream(&videoDec, 0, 0, videoCallback, &readBuf);
    if (isWithAudio) {
        videoDecSetStream(&videoDec, 2, 0, pcmCallback, &readBuf);
    }

    voBufCreate(&voBuf, UncAddr(voBufData), voBufTag, 2);

    th_param.entry = defMain;
    th_param.stack = defStack;
    th_param.stackSize = sizeof(defStack);
    th_param.initPriority = 0;
    th_param.gpReg = &_gp;
    th_param.option = 0;
    defaultTh = CreateThread(&th_param);
    StartThread(defaultTh, NULL);

    th_param.entry = videoDecMain;
    th_param.stack = videoDecStack;
    th_param.stackSize = sizeof(videoDecStack);
    th_param.initPriority = 0;
    th_param.gpReg = &_gp;
    th_param.option = 0;
    videoDecTh = CreateThread(&th_param);
    StartThread(videoDecTh, &videoDec);

    while (strFileOpen(&infile, bsfilename) == 0) {
        printf("Can't Open file %s\n", bsfilename);
    }

    videoDec.hid_vblank = AddIntcHandler(INTC_VBLANK_S, vblankHandler, 0);
    EnableIntc(INTC_VBLANK_S);

    videoDec.hid_endimage = AddDmacHandler(DMAC_GIF, handler_endimage, 0);
    EnableDmac(DMAC_GIF);
}

/*
================
termAll
================
*/
static void termAll(void)
{
    readBufDelete(&readBuf);
    voBufDelete(&voBuf);
    TerminateThread(videoDecTh);
    DeleteThread(videoDecTh);
    TerminateThread(defaultTh);
    DeleteThread(defaultTh);
    DisableDmac(DMAC_GIF);
    RemoveDmacHandler(DMAC_GIF, videoDec.hid_endimage);
    DisableIntc(INTC_VBLANK_S);
    RemoveIntcHandler(INTC_VBLANK_S, videoDec.hid_vblank);
    videoDecDelete(&videoDec);
    audioDecDelete(&audioDec);
    strFileClose(&infile);
    set_spu();
}

/*
================
defMain

The default thread gives up each turn until playback shuts down
================
*/
static void defMain(void)
{
    while (1) {
        switchThread();
    }
}

/*
================
ErrMessage

Prints a playback error and leaves the caller to decide whether to continue
================
*/
void ErrMessage(char *message)
{
    printf("[ Error ] %s\n", message);
}

/*
================
proceedAudio

Feeds the film's buffered sound to the IOP before playback starts and while the film plays
================
*/
void proceedAudio(void)
{
    audioDecSendToIOP(&audioDec);
}

/*
================
MoviePlay

Asks the thread of the films for a film and waits until it has ended. Returns 2 when a player has ended it, else 0. Film 0 of the table is never played.
================
*/
int MoviePlay(int whichmovie)
{
    movflag = whichmovie;
    if (whichmovie != 0) {
        do {
            sleep(1);
        } while (movflag != 0);
    }
    return padquit == 0 ? 0 : 2;
}
