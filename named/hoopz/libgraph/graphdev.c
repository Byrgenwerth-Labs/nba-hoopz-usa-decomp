/* graphdev.c -- GS image transfer packets */
#include "libgraph.h"
#include "libdev.h"
#include "libdma.h"

int printf(const char *format, ...);

/* Build the host-to-local transfer and image tags. The EE sync barrier
 * orders the packet stores before the caller can submit it to DMA. */
int sceGsSetDefLoadImage(sceGsLoadImage *lp, short dbp, short dbw, short dpsm,
                         short x, short y, short w, short h)
{
    int qwc = 0;
    switch (dpsm) {
    case GS_PSMCT32: case GS_PSMZ32:
        qwc = w * h >> 2;
        break;
    case GS_PSMCT24: case GS_PSMZ24:
        qwc = w * h * 3 >> 4;
        break;
    case GS_PSMCT16: case GS_PSMCT16S: case GS_PSMZ16: case GS_PSMZ16S:
        qwc = w * h >> 3;
        break;
    case GS_PSMT8: case GS_PSMT8H:
        qwc = w * h >> 4;
        break;
    case GS_PSMT4: case GS_PSMT4HL: case GS_PSMT4HH:
        qwc = w * h >> 5;
        break;
    }
    if (qwc > GS_MAX_LOOP) {
        printf("sceGsSetDefLoadImage: too big size\r\n");
        return 0;
    }
    GIF_CLEAR(lp->giftag1);
    GIF_CLEAR(lp->giftag0);
    lp->giftag0.NLOOP = 4;
    lp->giftag0.NREG = 1;
    lp->giftag0.REGS0 = GIF_AD;
    GS_WRITE(lp->bitbltbuf, (u_long)dbp << 32 | (u_long)dbw << 48 | (u_long)dpsm << 56);
    lp->bitbltbufaddr = GS_REG_BITBLTBUF;
    GS_WRITE(lp->trxpos, (u_long)x << 32 | (u_long)y << 48);
    lp->trxposaddr = GS_REG_TRXPOS;
    GS_WRITE(lp->trxreg, (u_long)w | (u_long)h << 32);
    lp->trxregaddr = GS_REG_TRXREG;
    GS_WRITE(lp->trxdir, 0);
    lp->trxdiraddr = GS_REG_TRXDIR;
    lp->giftag1.NLOOP = qwc;
    lp->giftag1.EOP = 1;
    lp->giftag1.FLG = GIF_IMAGE;
    __asm__("sync");
    return 6;
}
