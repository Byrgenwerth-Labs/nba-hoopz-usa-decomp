// csc.c -- MPEG macroblock conversion through the IPU
#include "libmpeg.h"
#include "ports.h"

#define CSC_LIMIT 1023

/* Convert a frame that fits in one transfer. */
static void _doCSC(sceIpuRGB32 *rgb, int blocks)
{
    sceMpegCbData cb;

    waitIpuReady();
    writeEEReg(&D3_MADR, PHYS(rgb));
    writeEEReg(&D3_QWC, blocks * MB_RGB_QWC);
    writeEEReg(&D3_CHCR, DMA_START);
    _sendIpuCommand(IPU_CSC | blocks);
    cb.type = sceMpegCbBackground;
    _dispatchMpegCallback(_theSceMpeg, &cb);
    do {
    } while ((readEEReg(&D3_CHCR) >> 8) & 1);
    waitIpuReady();
}

/* Acknowledge channel 3 and start the second transfer on the first interrupt.
 * The EE sync and ei complete the interrupt handler. */
static int _ch3dmaCSC(int channel)
{
    writeEEReg(&D_STAT, 1 << DMA_IPU_FROM);
    if (readEEReg(&D3_QWC) || (readEEReg(&D3_CHCR) & DMA_START)) {
        isCSCerror = 1;
        return 0;
    }
    if (!_cscDma.done) {
        writeEEReg(&D3_MADR, _cscDma.address);
        writeEEReg(&D3_QWC, _cscDma.qwc);
        writeEEReg(&D3_CHCR, DMA_START);
        writeEEReg(&IPU_CMD, IPU_CSC | _cscDma.count);
    }
    _cscDma.done++;
    __asm__("sync\n\tei");
    return 0;
}

/* Send the short block first and let the interrupt handler send the full block. */
static void _doCSC2(sceIpuRGB32 *rgb, int blocks)
{
    sceMpegCbData cb;
    int id, first = blocks - CSC_LIMIT;

    _cscDma.done = 0;
    _cscDma.address = PHYS(rgb + first);
    _cscDma.qwc = CSC_LIMIT * MB_RGB_QWC;
    _cscDma.count = CSC_LIMIT;
    isCSCerror = 0;
    waitIpuReady();
    id = AddDmacHandler(DMA_IPU_FROM, _ch3dmaCSC, 0);
    writeEEReg(&D_STAT, 1 << DMA_IPU_FROM);
    EnableDmac(DMA_IPU_FROM);

    writeEEReg(&D3_MADR, PHYS(rgb));
    writeEEReg(&D3_QWC, first * MB_RGB_QWC);
    writeEEReg(&D3_CHCR, DMA_START);
    writeEEReg(&IPU_CMD, IPU_CSC | first);
    cb.type = sceMpegCbBackground;
    _dispatchMpegCallback(_theSceMpeg, &cb);
    while (_cscDma.done < 2) {
        /* Wait for both channel interrupts. */
    }
    if (isCSCerror) {
        _Error("CSC handler error\n");
    }
    waitIpuReady();
    DisableDmac(DMA_IPU_FROM);
    RemoveDmacHandler(DMA_IPU_FROM, id);
}

/* Pause decoding while the IPU converts the reference image to RGB. */
void _csc_storeRefImage(RefImage *ref)
{
    MpegSystem *sys = MPEG_SYS(_theSceMpeg);
    int blocks = ref->widthMB * ref->heightMB;
    sceMpegCbData cb;

    cb.type = sceMpegCbStopDMA;
    _dispatchMpegCallback(_theSceMpeg, &cb);
    if (readEEReg(&IPU_CTRL) & IPU_ECD) {
        writeEEReg(&IPU_CTRL, IPU_RESET);
    }
    waitIpuReady();
    _sendIpuCommand(IPU_BCLR);
    waitIpuReady();

    writeEEReg(&D4_MADR, PHYS(ref->data));
    writeEEReg(&D4_QWC, blocks * MB_QWC);
    writeEEReg(&D4_CHCR, DMA_START | DMA_TO_DEVICE);
    if (blocks <= CSC_LIMIT) {
        _doCSC(sys->output, blocks);
    } else {
        _doCSC2(sys->output, blocks);
    }
    cb.type = sceMpegCbRestartDMA;
    _dispatchMpegCallback(_theSceMpeg, &cb);
}
