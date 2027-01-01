// isAudioOK (system/ps2/mov/movmain.c, 56 bytes): 0 of all instructions differ: it matches, but gives no code as long as readMpeg(), the only one that calls it, is open
/*
OPEN: it goes into the file together with readMpeg()
The conditional call at line 410 matches with readMpeg, its only caller.
*/
/*
================
isAudioOK

Tells whether the sound can start. A movie without sound always can.
================
*/
static int isAudioOK(void)
{
    return isWithAudio ? audioDecIsPreset(&audioDec) : 1;
}
