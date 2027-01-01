#include "libipu.h"
#include "ports.h"

void sceIpuInit(void);

/* Stop both DMA channels with interrupts masked, clear their counts and initialize the IPU. */
void sceMpegInit(void)
{
    maskInterrupts();
    writeEEReg(&D_ENABLEW, readEEReg(&D_ENABLER) | DMA_SUSPEND);
    writeEEReg(&D3_CHCR, readEEReg(&D3_CHCR) & ~DMA_START);
    writeEEReg(&D4_CHCR, readEEReg(&D4_CHCR) & ~DMA_START);
    writeEEReg(&D_ENABLEW, readEEReg(&D_ENABLER) & ~DMA_SUSPEND);
    EI();
    writeEEReg(&D3_QWC, 0);
    writeEEReg(&D4_QWC, 0);
    sceIpuInit();
}
