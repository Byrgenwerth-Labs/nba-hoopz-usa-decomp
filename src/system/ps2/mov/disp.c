// disp.c -- the pictures of a film on the screen (after Sony's sample code)

#include "common.h"
#include "system/ps2/mov/defs.h"

volatile int isCountVblank = 0;    // volatile: vblankHandler, 4 of 113 instructions differ without
volatile int vblankCount = 0;    // volatile: vblankHandler, 3 of 113 instructions differ without: the slot behind a call stays empty
int isFrameEnd = 0;
volatile int oddeven = 0;    // volatile: vblankHandler, 14 of 113 instructions differ without: all four bytes are loaded where two would do
volatile int handler_error = 0;    // volatile: vblankHandler, 3 of 113 instructions differ without: it is read back right after it is set

/*
================
clearGsMem

Fills the graphics memory of both frames with a colour and waits until that is done.
================
*/
void clearGsMem(int r, int g, int b, int disp_width, int disp_height)
{
    u_long giftag_clear[2] = { SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1), SCE_GIF_PACKED_AD };
    sceGifPacket packet;
    u_long128 *packetBase;
    sceDmaChan *dmaGif;

    packetBase = memalign(16, 96);

    dmaGif = sceDmaGetChan(SCE_DMA_GIF);

    *(u_long128 *) &db.giftag0 = 0;
    db.giftag0.NLOOP = 8;
    db.giftag0.EOP = 1;
    db.giftag0.NREG = 1;
    db.giftag0.REGS0 = 14;

    sceGsSetDefDrawEnv(&db.draw0, 0, (short) disp_width, ((disp_height / 2 + 31) / 32 + (disp_height + 31) / 32) * 64,
            0, 0);

    *(u_long *) &db.draw0.xyoffset1 = 0;

    FlushCache(WRITEBACK_DCACHE);
    sceGsSyncPath(0, 0);
    sceGsPutDrawEnv(&db.giftag0);

    sceGifPkInit(&packet, packetBase);
    sceGifPkReset(&packet);

    sceGifPkEnd(&packet, 0, 0, 0);

    sceGifPkOpenGifTag(&packet, *(u_long128 *) giftag_clear);
    sceGifPkAddGsAD(&packet, SCE_GS_PRIM, SCE_GS_SET_PRIM(6, 0, 0, 0, 0, 0, 0, 0, 0));

    sceGifPkAddGsAD(&packet, SCE_GS_RGBAQ, r | (long) g << 8 | (long) b << 16);
    sceGifPkAddGsAD(&packet, SCE_GS_XYZ2, 0);

    sceGifPkAddGsAD(&packet, SCE_GS_XYZ2, (long) (720 << 4) | (long) (2880 << 4) << 16);

    sceGifPkCloseGifTag(&packet);

    sceGifPkTerminate(&packet);

    FlushCache(WRITEBACK_DCACHE);
    sceGsSyncPath(0, 0);
    sceDmaSend(dmaGif, packet.pBase);
    sceGsSyncPath(0, 0);

    free(packetBase);
}

/*
================
setImageTag

Makes the DMA tags that show a field of a decoded frame. index 0 sends the frame to the graphics memory, in
blocks of 16 by 16 pixels, and draws the first field; index 1 draws the second field.
================
*/
void setImageTag(u_int *tags, void *image, int index, int image_w, int image_h)
{
    u_int dbp;                                             // our name
    u_int dbw;                                             // our name
    u_int dpsm;                                            // our name
    u_int dsax;                                            // our name
    u_int dsay;                                            // our name
    u_int rrw;                                             // our name
    u_int rrh;                                             // our name
    u_int xdir;                                            // our name
    int mbx = image_w >> 4;
    int mby = image_h >> 4;
    int i;
    int j;
    Rect tex;
    Rect poly;
    sceGifPacket packet;
    u_long giftag[2] = { SCE_GIF_SET_TAG(0, 0, 0, 0, 0, 1), SCE_GIF_PACKED_AD };
    u_long giftag_eop[2] = { SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1), SCE_GIF_PACKED_AD };

    sceGifPkInit(&packet, UncAddr(tags));
    sceGifPkReset(&packet);

    if (index == 0) {
        dbp = 0x1B00;
        dbw = 12;
        dpsm = 0;

        dsax = 0;
        dsay = 0;

        rrw = 16;
        rrh = 16;

        xdir = 0;

        sceGifPkCnt(&packet, 0, 0, 0);

        sceGifPkOpenGifTag(&packet, *(u_long128 *) giftag);
        sceGifPkAddGsAD(&packet, SCE_GS_BITBLTBUF, SCE_GS_SET_BITBLTBUF(0, 0, 0, dbp, dbw, dpsm));

        sceGifPkAddGsAD(&packet, SCE_GS_TRXREG, SCE_GS_SET_TRXREG(rrw, rrh));
        sceGifPkCloseGifTag(&packet);

        for (i = 0; i < mbx; i++) {
            for (j = 0; j < mby; j++) {
                u_long *tag;

                sceGifPkCnt(&packet, 0, 0, 0);

                sceGifPkOpenGifTag(&packet, *(u_long128 *) giftag);
                sceGifPkAddGsAD(&packet, SCE_GS_TRXPOS, SCE_GS_SET_TRXPOS(0, 0, i * 16 + dsax, j * 16 + dsay, 0));

                sceGifPkAddGsAD(&packet, SCE_GS_TRXDIR, xdir);
                sceGifPkCloseGifTag(&packet);

                tag = (u_long *) sceGifPkReserve(&packet, 4);
                *tag = SCE_GIF_SET_TAG(64, 0, 0, 0, 2, 0);
                tag[1] = 0;

                sceGifPkRef(&packet, DmaAddr(image), 64, 0, 0, 0);
                image = (char *) image + 16 * 16 * 4;
            }
        }
    }

    tex.x = 8;
    tex.y = 8;
    tex.w = image_w << 4;
    tex.h = image_h << 4;

    poly.x = (2048 - 320) << 4;    // in 16ths of a pixel; 2048 is the middle of the screen
    poly.y = (2048 - 120) << 4;
    poly.w = 640 << 4;
    poly.h = 240 << 4;

    sceGifPkEnd(&packet, 0, 0, 0);

    sceGifPkOpenGifTag(&packet, *(u_long128 *) giftag_eop);
    sceGifPkAddGsAD(&packet, SCE_GS_TEXFLUSH, 0);
    sceGifPkAddGsAD(&packet, SCE_GS_TEX1_1, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));

    // where the frame is, in a buffer 768 pixels wide
    sceGifPkAddGsAD(&packet, SCE_GS_TEX0_1, SCE_GS_SET_TEX0(0x1B00, 12, SCE_GS_PSMCT32, 10, 10, 0, 1, 0, 0, 0, 0, 0));

    sceGifPkAddGsAD(&packet, SCE_GS_PRIM, SCE_GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 0, 0));

    sceGifPkAddGsAD(&packet, SCE_GS_UV, tex.x | (long) tex.y << 16);
    sceGifPkAddGsAD(&packet, SCE_GS_XYZ2, poly.x | (long) poly.y << 16);
    sceGifPkAddGsAD(&packet, SCE_GS_UV, (tex.x + tex.w) | (long) (tex.y + tex.h) << 16);

    sceGifPkAddGsAD(&packet, SCE_GS_XYZ2, (poly.x + poly.w) | (long) (poly.y + poly.h) << 16);

    sceGifPkCloseGifTag(&packet);

    sceGifPkTerminate(&packet);
}

/*
================
vblankHandler

Runs at each vertical blank. Shows the first field of the oldest frame when an even field starts and its
second field when an odd one starts.
================
*/
int vblankHandler(int val)
{
    sceDmaChan *dmaGif_loadimage = sceDmaGetChan(SCE_DMA_GIF);

    oddeven = *GS_CSR >> 13 & 1;                           // the field that is shown

    if (isCountVblank) {
        VoTag *tag;

        vblankCount++;

        handler_error = sceGsSyncPath(1, 0);
        if (handler_error == 0) {
            tag = voBufGetTag(&voBuf);
            if (!tag) {
                frd++;                                     // no picture is ready
                ENABLE_INTERRUPTS();
                return 0;
            }

            sceGsSetHalfOffset(oddeven & 1 ? UncAddr(&db.draw1) : UncAddr(&db.draw0), 2048, 2048, oddeven ^ 1);

            if (oddeven == 0 && tag->status == 2) {
                sceGsSwapDBuff(&db, 0);

                sceGsSyncPath(0, 0);
                sceDmaSend(dmaGif_loadimage, &tag->v);

                tag->status = 1;
            } else if (oddeven == 1 && tag->status == 1) {
                sceGsSwapDBuff(&db, 1);

                sceGsSyncPath(0, 0);
                sceDmaSend(dmaGif_loadimage, &tag->v[1]);

                tag->status = 0;

                isFrameEnd = 1;
            }
        }
    }
    ExitHandler();
    return 0;
}

/*
================
handler_endimage

Releases a film frame for reuse once the second field has been sent.
Returns zero for either field.
================
*/
int handler_endimage(int val)
{
    if (isFrameEnd) {
        voBufDecCount(&voBuf);
        isFrameEnd = 0;
    }
    ExitHandler();
    return 0;
}

/*
================
startDisplay

Lets vblankHandler show frames, from the next field of the other kind than waitEven on.
================
*/
void startDisplay(int waitEven)
{
    while (sceGsSyncV(0) == waitEven) {
    }

    frd = 0;
    isCountVblank = 1;
    vblankCount = 0;
}

/*
================
endDisplay

Stops the vertical blank handler from sending more film frames
================
*/
void endDisplay(void)
{
    isCountVblank = 0;
    frd = 0;
}
