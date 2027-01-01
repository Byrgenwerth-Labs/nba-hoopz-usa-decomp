// mpc.c -- MPEG picture decoding, DMA and IPU commands
#include "libmpeg.h"
#include "ports.h"

/* The upper half reports whether the IPU is still busy. */
static __inline__ long readIpuDouble(const u_long *port)
{
    return *(volatile const long *)port;
}

#define WAIT_SPR() WAIT_WHILE((readEEReg(&D9_CHCR) >> 8) & 1)

static int _slice0(int, int);
static int _skipMB0(Predictors, int *, FieldSelect, int *);
static int _decMB0(int *, int *, int *, Predictors, FieldSelect, int *);

/* Queue reference pairs in scratchpad and record the destination macroblock.
 * The EE sync instruction orders the tag writes before the DMA launch. */
static int _motionComp0(int address, int increment, int type, int motion,
                        Predictors pmv, FieldSelect field, int *dm)
{
    int x = address % _widthMB, y = address / _widthMB;
    int py = y << 4, px = x << 4;
    int intra = type & MB_INTRA;
    if (intra) {
        WAIT_SPR();
        MB.predict = 0;
    } else {
        int i, count;
        MpegDmaTag *tag;
        if (motion < MOTION_FIELD || motion > MOTION_DMV) {
            _Error1("Invalid modion type -- ignored(%d)", motion);
            _isError = 1;
            return 0;
        }
        _getAllRefs(px, py, type, motion, pmv, field, dm);
        WAIT_SPR();
        tag = (MpegDmaTag *)(PHYS(_sprtag) | UNCACHED);
        count = MB.count;
        for (i = 0; i < count; i++) {
            int id = i == count - 1 ? DMA_REFE : DMA_REF;
            tag[0].descriptor = DMA_TAG(MB.left[i], DMA_REF, 2 * MB_QWC);
            tag[1].descriptor = DMA_TAG(MB.right[i], id, 2 * MB_QWC);
            tag += 2;
        }
        __asm__("sync" : : : "memory");
        writeEEReg(&D9_SADR, (u_int)MB.scratch);
        writeEEReg(&D9_TADR, (u_int)_sprtag);
        writeEEReg(&D9_QWC, 0);
        writeEEReg(&D9_CHCR, DMA_START | DMA_CHAIN | DMA_TO_DEVICE);
        MB.predict = 1;
    }
    if (increment == 1 && (type & MB_PATTERN))
        MB.fieldDct = 1;
    else
        MB.fieldDct = 0;
    MB.intra = intra;
    if (_picture_structure == FRAME_PICTURE)
        MB.dest = _curFrame->data + x * _curFrame->heightMB + y;
    else {
        RefImage *ref = _picture_structure == BOTTOM_FIELD ? _curBot : _curTop;
        MB.dest = ref->data + x * ref->heightMB + y;
    }
    return 1;
}

/* Interpolate references, then copy or add the decoded residual. */
static void _doMC(int index)
{
    int i;
    if (_mbcont.work[index].predict) {
        for (i = 0; i < _mbcont.work[index].count; i++) {
            _mbcont.work[index].luma[i](&_mbcont.work[index].y[i]);
            _mbcont.work[index].chroma[i](&_mbcont.work[index].uv[i]);
        }
    }
    if (_mbcont.work[index].intra && _mbcont.work[index].skip)
        _Error("intra && skip MB");
    if (_mbcont.work[index].intra)
        _copyRefImage(_mbcont.work[index].dest, _mbcont.work[index].decoded);
    else if (_mbcont.work[index].skip)
        _copyRefImage(_mbcont.work[index].dest, _refBlockp);
    else
        _copyAddRefImage(_mbcont.work[index].dest, _refBlockp, _mbcont.work[index].decoded);
}

/* Wait for residual DMA, requesting more input as needed. COP0 DI/EI
 * protect the abort path if the IPU reports a decoding error. */
int _waitBdecOut(void)
{
    sceMpegCbData request;
    int ok = 1, bit;
    long top;
    _waitIpuIdle();
    while (readEEReg(&D3_QWC) && !(readEEReg(&IPU_CTRL) & IPU_ECD)) {
        if (!readEEReg(&D4_QWC) && !((readEEReg(&D4_CHCR) >> 8) & 1)) {
            request.type = sceMpegCbNodata;
            _dispatchMpegCallback(_theSceMpeg, &request);
        }
    }
    top = readIpuDouble(&IPU_TOP);
    bit = readEEReg(&IPU_BP) & 31;
    _top32 = top;
    _top32len = top < 0 ? (bit ? 32 - bit : 0) : 32;
    if (readEEReg(&IPU_CTRL) & IPU_ECD) {
        sceMpegCbData cb;
        _Error("Error code detected(BDEC)");
        cb.type = sceMpegCbStopDMA;
        _dispatchMpegCallback(_theSceMpeg, &cb);
        writeEEReg(&IPU_CTRL, IPU_RESET);
        cb.type = sceMpegCbRestartDMA;
        _dispatchMpegCallback(_theSceMpeg, &cb);
        maskInterrupts();
        writeEEReg(&D_ENABLEW, readEEReg(&D_ENABLER) | DMA_SUSPEND);
        writeEEReg(&D3_CHCR, 0);
        writeEEReg(&D_ENABLEW, readEEReg(&D_ENABLER) & ~DMA_SUSPEND);
        EI();
        writeEEReg(&D3_QWC, 0);
        ok = 0;
    }
    return ok;
}

/* Decode slices until the picture ends and finish the delayed macroblock. */
int _pictureData0(int frame)
{
    int blocks = _widthMB * _heightMB;
    int result;
    if (_picture_structure != FRAME_PICTURE)
        blocks >>= 1;
    _mbcont.pending = _mbcont.index = 0;
    do {
        result = _slice0(frame, blocks);
    } while (result == SLICE_RETRY || result == SLICE_NEXT);
    _waitIpuIdle();
    if (!_waitBdecOut())
        result = SLICE_ERROR;
    WAIT_SPR();
    if (!result)
        _doMC(!_mbcont.index);
    if (result == SLICE_RETRY || result == SLICE_ERROR)
        _Error("= Skip to the next picture =");
    return result == SLICE_DONE;
}

/* Read a slice start code and reset the motion predictors. */
static int _sliceA0(int blocks, int *address, int *increment, Predictors pmv)
{
    int extension;
    u_int code;
    _isError = 0;
    _nextStartCode();
    code = _peepBit(32);
    if (code < SLICE_FIRST || code > SLICE_LAST) {
        _Error1("slice_start_code(0x%08x) out of range", code);
        return SLICE_ERROR;
    }
    _flushBuf(32);
    extension = _sliceB();
    *increment = _mbAddressIncrement();
    if (_isError) {
        _Error("_sliceA0(): error happens");
        return SLICE_RETRY;
    }
    *address = ((extension << 7) + (code & 255) - 1) * _widthMB + *increment - 1;
    *increment = 1;
    _sp_dcr = 1;
    pmv[0][0][0] = pmv[0][0][1] = pmv[1][0][0] = pmv[1][0][1] = 0;
    pmv[0][1][0] = pmv[0][1][1] = pmv[1][1][0] = pmv[1][1][1] = 0;
    return SLICE_DONE;
}

/* Alternate the two work slots to overlap motion compensation with decoding. */
static int _slice0(int frame, int blocks)
{
    Predictors pmv;
    FieldSelect field;
    int dm[2];
    int address = 0, increment = 0, type, motion, dct;
    int result = _sliceA0(blocks, &address, &increment, pmv);
    if (result)
        return result;
    _isError = 0;
    for (;;) {
        if (address >= blocks)
            return SLICE_DONE;
        MB.skip = 0;
        if (!_waitBdecOut())
            return SLICE_ERROR;
        if (!increment) {
            if (!_peepBit(23) || _isError) {
                _isError = 0;
                return SLICE_NEXT;
            }
            increment = _mbAddressIncrement();
            if (_isError) {
                _isError = 0;
                return SLICE_RETRY;
            }
        }
        if (address >= blocks) {
            _Error("Too many macroblocks in picture");
            return SLICE_ERROR;
        }
        if (increment == 1) {
            if (!_decMB0(&type, &motion, &dct, pmv, field, dm)) {
                _isError = 0;
                return SLICE_RETRY;
            }
        } else if (!_skipMB0(pmv, &motion, field, &type)) {
            _isError = 0;
            return SLICE_ERROR;
        }
        if (!_motionComp0(address, increment, type, motion, pmv, field, dm)) {
            _isError = 0;
            return SLICE_ERROR;
        }
        if (address)
            _doMC(_mbcont.index ^ 1);
        _mbcont.index ^= 1;
        address++;
        increment--;
    }
}

/* Set up motion prediction for a skipped macroblock. */
static int _skipMB0(Predictors pmv, int *motion, FieldSelect field, int *type)
{
    int ok = 1;
    _sp_dcr = 1;
    MB.skip = 1;
    if (_picture_coding_type == P_TYPE) {
        pmv[0][0][0] = pmv[0][0][1] = pmv[1][0][0] = pmv[1][0][1] = 0;
    }
    if (_picture_structure == FRAME_PICTURE)
        *motion = MOTION_FRAME;
    else {
        *motion = MOTION_FIELD;
        field[0][0] = field[0][1] = _picture_structure == BOTTOM_FIELD;
    }
    if (_picture_coding_type == I_TYPE) {
        _Error("skiped macroblock in I picure is not allowed");
        ok = 0;
    }
    *type &= ~MB_INTRA;
    return ok;
}

/* Decode one macroblock header and motion data, then launch IPU block decoding. */
static int _decMB0(int *type, int *motion, int *dct, Predictors pmv, FieldSelect field, int *dm)
{
    int count, format, dual, scale;
    writeEEReg(&IPU_CTRL, (readEEReg(&IPU_CTRL) & ~(7 << IPU_CTRL_PCT)) | (_picture_coding_type << IPU_CTRL_PCT));
    *type = _ipuVdec(MBTYPE_TABLE);
    if (!*type) {
        _Error("Invalid macroblock_type code: 0");
        _isError = 1;
        return 0;
    }
    if (*type & (MB_FORWARD | MB_BACKWARD)) {
        if (_picture_structure == FRAME_PICTURE && _frame_pred_frame_dct)
            *motion = MOTION_FRAME;
        else
            *motion = _nextBit(2);
    } else if ((*type & MB_INTRA) && _concealment_motion_vectors) {
        *motion = _picture_structure == FRAME_PICTURE ? MOTION_FRAME : MOTION_FIELD;
    }
    if (_picture_structure == FRAME_PICTURE) {
        count = *motion == MOTION_FIELD ? 2 : 1;
        format = *motion == MOTION_FRAME;
    } else {
        count = *motion == MOTION_FRAME ? 2 : 1;
        format = 0;
    }
    dual = *motion == MOTION_DMV;
    scale = !format && _picture_structure == FRAME_PICTURE;
    *dct = _picture_structure == FRAME_PICTURE && !_frame_pred_frame_dct &&
           (*type & (MB_INTRA | MB_PATTERN)) ? _nextBit(1) : 0;
    if (*type & MB_QUANT)
        _qscqsc = _nextBit(5);
    if ((*type & MB_FORWARD) || ((*type & MB_INTRA) && _concealment_motion_vectors)) {
        if (_isMpeg2)
            _motionVectors(pmv, dm, field, 0, count, format, _f_code[0][0] - 1,
                           _f_code[0][1] - 1, dual, scale);
        else
            _motionVector(pmv[0][0], dm, _forward_f_code - 1, _forward_f_code - 1,
                          0, 0, _full_pel_forward_vector);
    }
    if (_isError)
        return 0;
    if (*type & MB_BACKWARD) {
        if (_isMpeg2)
            _motionVectors(pmv, dm, field, 1, count, format, _f_code[1][0] - 1,
                           _f_code[1][1] - 1, 0, scale);
        else
            _motionVector(pmv[0][1], dm, _backward_f_code - 1, _backward_f_code - 1,
                          0, 0, _full_pel_backward_vector);
    }
    if (_isError)
        return 0;
    if ((*type & MB_INTRA) && _concealment_motion_vectors)
        _flushBuf(1);
    if (*type & (MB_INTRA | MB_PATTERN)) {
        writeEEReg(&D3_MADR, PHYS(MB.decoded) | DMA_SCRATCHPAD);
        writeEEReg(&D3_QWC, sizeof(sceIpuRAW16) / 16);
        writeEEReg(&D3_CHCR, DMA_START | DMA_FROM_DEVICE);
        _waitIpuIdle();
        _sendIpuCommand(IPU_BDEC | ((*type & MB_INTRA) << IPU_BDEC_MBI) |
                        (_sp_dcr << IPU_BDEC_DCR) | (*dct << IPU_BDEC_DT) |
                        (_qscqsc << IPU_BDEC_QSC));
    } else {
        MB.skip = 1;
    }
    _sp_dcr = 0;
    if (_isError)
        return 0;
    if (!(*type & MB_INTRA))
        _sp_dcr = 1;
    if ((*type & MB_INTRA) && !_concealment_motion_vectors) {
        pmv[0][0][0] = pmv[0][0][1] = pmv[1][0][0] = pmv[1][0][1] = 0;
        pmv[0][1][0] = pmv[0][1][1] = pmv[1][1][0] = pmv[1][1][1] = 0;
    }
    if (_picture_coding_type == P_TYPE && !(*type & (MB_INTRA | MB_FORWARD))) {
        pmv[0][0][0] = pmv[0][0][1] = pmv[1][0][0] = pmv[1][0][1] = 0;
        if (_picture_structure == FRAME_PICTURE)
            *motion = MOTION_FRAME;
        else {
            *motion = MOTION_FIELD;
            field[0][0] = _picture_structure == BOTTOM_FIELD;
        }
    }
    return 1;
}

/* The IPU commands that invalidate the bit cache, indexed by command nibble. */
static int _isDirty[10] = { 1, 1, 0, 0, 0, 1, 1, 1, 1, 1 };

/* Submit a command through the IPU port and invalidate lookahead as needed. */
static __inline__ void submitCommand(u_int command)
{
    writeEEReg(&IPU_CMD, command);
    _isTop32dirty = _isDirty[command >> IPU_CMD_SHIFT];
}

/* Poll the control register until completion or a decode error. */
static __inline__ void waitCommand(void)
{
    int count = 0;

    if ((readEEReg(&IPU_CTRL) & (IPU_BUSY | IPU_ECD)) == IPU_BUSY) {
        do {
            if (count++ > MPEG_TIMEOUT) {
                _dispatchMpegCbNodata(_theSceMpeg);
                count = 0;
            }
        } while ((readEEReg(&IPU_CTRL) & (IPU_BUSY | IPU_ECD)) == IPU_BUSY);
    }
}

/* Issue an IPU command and update the bit cache flag. */
void _sendIpuCommand(u_int command)
{
    submitCommand(command);
}

/* Wait for the IPU to finish its current command. */
void _waitIpuIdle(void)
{
    waitCommand();
}

/* Wait on the 64-bit command register and return its result. */
long _waitIpuIdle64(void)
{
    int count = 0;
    long result;

    result = readIpuDouble(&IPU_CMD64);
    if (result < 0 && !(readEEReg(&IPU_CTRL) & IPU_ECD)) {
        do {
            if (count++ > MPEG_TIMEOUT) {
                _dispatchMpegCbNodata(_theSceMpeg);
                count = 0;
            }
            result = readIpuDouble(&IPU_CMD64);
        } while (result < 0 && !(readEEReg(&IPU_CTRL) & IPU_ECD));
    }
    return result;
}

/* Decode a variable-length symbol and refresh the available lookahead. */
int _ipuVdec(int table)
{
    int count = 0, bit;
    long result, top;
    u_int command = IPU_VDEC | (table << IPU_VDEC_TABLE_SHIFT);

    waitCommand();
    submitCommand(command);
    while ((result = readIpuDouble(&IPU_CMD64)) < 0) {
        if (count++ > MPEG_TIMEOUT) {
            count = 0;
            _dispatchMpegCbNodata(_theSceMpeg);
        }
    }
    top = readIpuDouble(&IPU_TOP);
    bit = readEEReg(&IPU_BP) & 31;
    _top32 = top;
    _top32len = top < 0 ? (-bit & 31) : 32;
    _isError = (int)result == 0;
    return (short)result;
}

/* Peek at the next bits without advancing the hardware bit pointer. */
u_int _peepBit(int bits)
{
    if (_isTop32dirty || _top32len < bits) {
        waitCommand();
        submitCommand(IPU_FDEC);
        _top32 = _waitIpuIdle64();
        _top32len = 32;
    }
    return _top32 >> (32 - bits);
}

/* Discard bits and refill the lookahead word. */
void _flushBuf(int bits)
{
    waitCommand();
    submitCommand(IPU_FDEC | bits);
    _top32 = _waitIpuIdle64();
    _top32len = 32;
}

/* Extract high bits, advance the stream, and save the new lookahead. */
u_int _nextBit(int bits)
{
    u_int result;

    waitCommand();
    if (_isTop32dirty || _top32len < bits) {
        submitCommand(IPU_FDEC);
        _top32 = _waitIpuIdle64();
    }
    result = _top32 >> (32 - bits);
    _top32len = 32;
    submitCommand(IPU_FDEC | bits);
    _top32 = _waitIpuIdle64();
    return result;
}

/* Byte-align and search for the 24-bit start code prefix. */
void _nextStartCode(void)
{
    int skip;

    _waitIpuIdle();
    skip = -(readEEReg(&IPU_BP) & 7) & 7;
    if (skip) {
        _flushBuf(skip);
    }
    while (_peepBit(24) != 1) {
        _flushBuf(8);
    }
}

/* Copy raw YCbCr macroblock columns through scratchpad DMA. */
void _cpr8(RefImage *ref)
{
    MpegSystem *sys = MPEG_SYS(_theSceMpeg);
    u_int src = PHYS(ref->data), base = PHYS(sys->output);
    int passes, bytes, stride, qwc, pass, col;
    if (_picture_structure == FRAME_PICTURE || !sys->outHeight) {
        bytes = ref->heightMB * MB_BYTES;
        qwc = bytes >> 4;
        stride = sys->outHeight ? (sys->outHeight >> 4) * MB_BYTES : bytes;
        passes = 1;
    } else {
        bytes = (ref->heightMB >> 1) * MB_BYTES;
        qwc = bytes >> 4;
        stride = (sys->outHeight >> 4) * (MB_BYTES / 2);
        passes = 2;
    }
    for (pass = 0; pass < passes; pass++) {
        u_int dst = base;
        for (col = 0; col < ref->widthMB; col++) {
            writeEEReg(&D9_SADR, 0);
            writeEEReg(&D9_MADR, src);
            writeEEReg(&D9_QWC, qwc);
            writeEEReg(&D9_CHCR, DMA_START | DMA_TO_DEVICE);
            WAIT_WHILE((readEEReg(&D9_CHCR) >> 8) & 1);
            writeEEReg(&D8_SADR, 0);
            writeEEReg(&D8_MADR, dst);
            writeEEReg(&D8_QWC, qwc);
            writeEEReg(&D8_CHCR, DMA_START | DMA_FROM_DEVICE);
            WAIT_WHILE(readEEReg(&D8_CHCR) & DMA_START);
            WAIT_WHILE(readEEReg(&D8_QWC));
            src += bytes;
            dst += stride;
        }
        base += sys->outBlocks * (MB_BYTES / 2);
    }
}
