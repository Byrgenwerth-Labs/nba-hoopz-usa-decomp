// dma.h -- coordinate IPU register access with EE interrupts
#ifndef HOOPZ_IPU_DMA_H
#define HOOPZ_IPU_DMA_H

#include "libipu.h"
#include "../libmpeg/ports.h"

/* Suspend DMA around the channel change. DI and EI use EE interrupt instructions. */
static __inline__ void setIpuChannel(u_int *channel, u_int control)
{
    maskInterrupts();
    writeEEReg(&D_ENABLEW, readEEReg(&D_ENABLER) | DMA_SUSPEND);
    writeEEReg(channel, control);
    writeEEReg(&D_ENABLEW, readEEReg(&D_ENABLER) & ~DMA_SUSPEND);
    EI();
}

#endif
