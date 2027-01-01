#include "libmpeg.h"
#include "ports.h"

#define MAX_CHUNK 0xfff40

/* guess: The tag array follows the size and alignment of the shared decoder. */
static MpegDmaTag _bstag[129] __attribute__((aligned(64)));

/* Reset decoding state. COP0 DI/EI protect the DMA channel shutdown. */
void _clearEach(void)
{
    _isTop32dirty = 1;
    _sp_dcr = 0;
    maskInterrupts();
    writeEEReg(&D_ENABLEW, readEEReg(&D_ENABLER) | DMA_SUSPEND);
    writeEEReg(&D3_CHCR, 0);
    writeEEReg(&D4_CHCR, 0);
    writeEEReg(&D9_CHCR, 0);
    writeEEReg(&D_ENABLEW, readEEReg(&D_ENABLER) & ~DMA_SUSPEND);
    EI();
    writeEEReg(&D3_QWC, 0);
    writeEEReg(&D4_QWC, 0);
    writeEEReg(&D9_QWC, 0);
    writeEEReg(&IPU_CTRL, IPU_RESET);
    sceIpuSync(0, 0);
}

/* Print a decoder diagnostic. */
void _ErrMessage(char *message)
{
    printf("[MPEG ERROR]%s\n", message);
}

/* Build the DMA chain for the input and start channel 4. */
void _sendDataToIPU(u_char *data, int bytes)
{
    MpegDmaTag *tag = (MpegDmaTag *)(PHYS(_bstag) | UNCACHED);

    while (bytes > 0) {
        int chunk = bytes > MAX_CHUNK ? MAX_CHUNK : bytes;
        int id, qwc;

        bytes -= chunk;
        id = bytes ? DMA_REF : DMA_REFE;
        qwc = (chunk + 15) / 16;
        tag++->descriptor = DMA_TAG(data, id, qwc);
        data += chunk;
    }
    writeEEReg(&D4_TADR, PHYS(_bstag));
    writeEEReg(&D4_QWC, 0);
    writeEEReg(&D4_CHCR, DMA_START | DMA_CHAIN | DMA_TO_DEVICE);
}

/* Pause bitstream input while sending one default 8 by 8 matrix. */
static void _setDefaultQM(u_int cmd, u_char *matrix)
{
    sceMpegCbData cb;

    cb.type = sceMpegCbStopDMA;
    _dispatchMpegCallback(_theSceMpeg, &cb);
    _waitIpuIdle();
    writeEEReg(&IPU_CMD, IPU_BCLR);
    _waitIpuIdle();
    writeEEReg(&D4_MADR, PHYS(matrix));
    writeEEReg(&D4_QWC, 4);
    writeEEReg(&D4_CHCR, DMA_START | DMA_TO_DEVICE);
    _sendIpuCommand(cmd);
    _waitIpuIdle();
    cb.type = sceMpegCbRestartDMA;
    _dispatchMpegCallback(_theSceMpeg, &cb);
}
