#include "graph.h"
#include "dma.h"

int printf(const char *format, ...);

#define D2_CHCR (*(volatile u_int *)0x1000a000)
#define D2_MADR (*(volatile u_int *)0x1000a010)
#define D2_QWC  (*(volatile u_int *)0x1000a020)
#define DMA_TIMEOUT 0x1000000
#define DMA_ADDRESS 0x0fffffff
#define DMA_SPR 0x80000000
#define SPR_BASE 0x70000000

/* Poll the GIF channel and send the draw environment through DMA channel 2. */
int sceGsPutDrawEnv(sceGifTag *giftag)
{
    u_int count = 0;

    if (D2_CHCR & DMA_START) {
        do {
            if (count++ > DMA_TIMEOUT) {
                printf("sceGsPutDrawEnv: DMA Ch.2 does not terminate\r\n");
                return -1;
            }
        } while (D2_CHCR & DMA_START);
    }
    D2_QWC = giftag->NLOOP + 1;
    if (((u_int)giftag & SPR_BASE) == SPR_BASE) {
        D2_MADR = ((u_int)giftag & DMA_ADDRESS) | DMA_SPR;
    } else {
        D2_MADR = (u_int)giftag & DMA_ADDRESS;
    }
    D2_CHCR = DMA_FROM_MEM | DMA_START;
    return 0;
}
