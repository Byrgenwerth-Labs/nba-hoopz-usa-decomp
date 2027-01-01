// readMpeg (system/ps2/mov/movmain.c, 680 bytes): 20 of 174 instructions differ
/*
OPEN: one decision of the compiler: it works `writerest < 5` out right behind the statement that changes writerest and keeps the result on the stack until the end of the loop. The original works
it out at the end, four times, in the slots behind the jumps that lead there. Everything else is the same.
Tried: `writerest > 4`, `break` at the top of an endless loop, `writerest = writerest - proceed`, both orders of the statement and the call in front of it, three nested ifs for the last
condition.
Early writerest test spills instead of four slti slots at the loop tail. Split decoder test and chained size tie. Separate pad statements give 95.
*/
/*
================
readMpeg

Feeds the decoder with the film file until its end, and shows the pictures as soon as two are ready. Start or cross on any pad ends the last two films of the table, INTRO and END.
================
*/
static int readMpeg(VideoDec *vd, ReadBuf *rb, StrFile *file)
{
    u_char *put_ptr;
    u_char *get_ptr;
    int putsize;
    int getsize;
    int readrest;
    int writerest;
    int count;
    int proceed;
    int isStarted;

    readrest = file->size;
    writerest = file->size;
    isStarted = 0;

    while (writerest >= 5 && videoDecGetState(vd) != 3) {
        padquit = 0;
        if (movflag >= 3) {
            int padval;

            PadRead();
            padval = SY_PerGetData(0) | SY_PerGetData(1) | SY_PerGetData(2) | SY_PerGetData(3) | SY_PerGetData(4) | SY_PerGetData(5);
            if ((padval & (PAD_START | PAD_CROSS)) && vd->mpeg.frameCount >= 11) {
                videoDecAbort(&videoDec);
                padquit = 1;
            }
        }

        putsize = readBufBeginPut(rb, &put_ptr);
        if (readrest > 0 && putsize >= 0x10000) {
            count = strFileRead(file, put_ptr, 0x10000);
            readBufEndPut(rb, count);
            readrest -= count;
        }

        switchThread();

        getsize = readBufBeginGet(rb, &get_ptr);
        if (getsize > 0) {
            proceed = sceMpegDemuxPssRing((sceMpeg *) vd, get_ptr, getsize, (u_char *) rb, rb->size);
            readBufEndGet(rb, proceed);
            writerest -= proceed;
        }

        proceedAudio();

        if (isStarted == 0 && voBufIsFull(&voBuf) && isAudioOK()) {
            startDisplay(1);
            if (isWithAudio) {
                audioDecStart(&audioDec);
            }
            isStarted = 1;
        }
    }

    while (!videoDecFlush(vd)) {
        switchThread();
    }
    while (!videoDecIsFlushed(vd) && videoDecGetState(vd) != 3) {
        switchThread();
    }
    endDisplay();
    if (isWithAudio) {
        audioDecReset(&audioDec);
    }
    return 1;
}
