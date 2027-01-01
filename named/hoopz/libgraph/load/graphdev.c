// graphdev.c -- load a GIF image through DMA channel 2
#include "graph.h"

int printf(const char *format, ...);

/* Preserve the scratchpad bit when programming the GIF channel. */
static __inline__ void setGifAddress(const void *p)
{
    u_int addr = (u_int)p;

    if ((addr & SCRATCHPAD) == SCRATCHPAD) {
        *(volatile u_int *)D2_MADR = (addr & DMA_PHYSICAL) | DMA_SPR;
    } else {
        *(volatile u_int *)D2_MADR = addr & DMA_PHYSICAL;
    }
}

#define WAIT_GIF() while (*(volatile u_int *)D2_CHCR & DMA_STR) { \
    if (count++ > DMA_TIMEOUT) { \
        printf("sceGsExecLoadImage: DMA Ch.2 does not terminate\r\n"); \
        return -1; \
    } \
}

/* Send the GIF setup packet, then launch image DMA via the channel registers. */
int sceGsExecLoadImage(sceGsLoadImage *lp, u_long128 *srcaddr)
{
    u_int count = 0;
    WAIT_GIF();
    *(volatile u_int *)D2_QWC = sizeof(*lp) / 16;
    setGifAddress(lp);
    *(volatile u_int *)D2_CHCR = DMA_SEND;
    WAIT_GIF();
    *(volatile u_int *)D2_QWC = lp->giftag1.NLOOP;
    setGifAddress(srcaddr);
    *(volatile u_int *)D2_CHCR = DMA_SEND;
    return 0;
}
