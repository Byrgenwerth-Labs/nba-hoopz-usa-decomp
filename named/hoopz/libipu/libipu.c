#include "dma.h"

/* Stop input, drain the output FIFO and save IPU state. Channel shutdown uses COP0 DI/EI. */
void sceIpuStopDMA(sceIpuDmaEnv *env)
{
    maskInterrupts();
    writeEEReg(&D_ENABLEW, readEEReg(&D_ENABLER) | DMA_SUSPEND);
    writeEEReg(&D4_CHCR, DMA_TO_DEVICE);
    writeEEReg(&D_ENABLEW, readEEReg(&D_ENABLER) & ~DMA_SUSPEND);
    EI();
    env->d4madr = readEEReg(&D4_MADR);
    env->d4tadr = readEEReg(&D4_TADR);
    env->d4qwc = readEEReg(&D4_QWC);
    env->d4chcr = readEEReg(&D4_CHCR);
    do {
    } while (readEEReg(&IPU_CTRL) & IPU_OF_COUNT);
    maskInterrupts();
    writeEEReg(&D_ENABLEW, readEEReg(&D_ENABLER) | DMA_SUSPEND);
    writeEEReg(&D3_CHCR, 0);
    writeEEReg(&D_ENABLEW, readEEReg(&D_ENABLER) & ~DMA_SUSPEND);
    EI();
    env->d3madr = readEEReg(&D3_MADR);
    env->d3qwc = readEEReg(&D3_QWC);
    env->d3chcr = readEEReg(&D3_CHCR);
    env->ipubp = readEEReg(&IPU_BP);
    env->ipuctrl = readEEReg(&IPU_CTRL);
}

/* Rewind the input by the buffered quadwords and restart each channel with data remaining.
 * Channel restarts use the COP0-protected channel setup. */
void sceIpuRestartDMA(sceIpuDmaEnv *env)
{
    u_int bp = env->ipubp & IPU_BP_MASK;
    u_int buffered = ((env->ipubp >> 16) & 3) + ((env->ipubp >> 8) & 15);
    u_int address = env->d4madr - buffered * 16;
    u_int count = env->d4qwc + buffered;
    u_int control;

    if (env->d3madr && env->d3qwc) {
        writeEEReg(&D3_MADR, env->d3madr);
        writeEEReg(&D3_QWC, env->d3qwc);
        control = env->d3chcr | DMA_START;
        maskInterrupts();
        writeEEReg(&D_ENABLEW, readEEReg(&D_ENABLER) | DMA_SUSPEND);
        writeEEReg(&D3_CHCR, control);
        writeEEReg(&D_ENABLEW, readEEReg(&D_ENABLER) & ~DMA_SUSPEND);
        EI();
    }
    waitIpuReady();
    writeEEReg(&IPU_CMD, IPU_BCLR | bp);
    waitIpuReady();
    if (address && count) {
        writeEEReg(&D4_MADR, address);
        writeEEReg(&D4_TADR, env->d4tadr);
        writeEEReg(&D4_QWC, count);
        control = env->d4chcr | DMA_START;
        maskInterrupts();
        writeEEReg(&D_ENABLEW, readEEReg(&D_ENABLER) | DMA_SUSPEND);
        writeEEReg(&D4_CHCR, control);
        writeEEReg(&D_ENABLEW, readEEReg(&D_ENABLER) & ~DMA_SUSPEND);
        EI();
    }
}
