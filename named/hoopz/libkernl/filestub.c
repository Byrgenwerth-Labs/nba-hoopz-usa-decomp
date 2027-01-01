#include "filestub.h"

static int _fs_init = 0;
/* guess: The gap to the receive buffer gives an upper bound on the send buffer size. */
static char _send_data[FS_SEND_SIZE] DMA_ALIGN;
static int _rcv_data[16] DMA_ALIGN;
static SifReadEdges _intr_data DMA_ALIGN;
static FsFile _iob[FS_MAX];
static sceSifClientData _cd;
static char _fsversion[FS_VERSION_SIZE];

/* Reserve a free slot. Assembly in DI and EI protects the flag change. */
static FsFile *new_iob(void)
{
    FsFile *file;

    DI();
    for (file = _iob; file < &_iob[FS_MAX]; file++) {
        if (!file->flags) {
            file->flags = FS_USED;
            EI();
            return file;
        }
    }
    EI();
    return 0;
}

/* Translate a local descriptor into its file slot. */
static FsFile *get_iob(int fd)
{
    if (fd < 0 || fd >= FS_MAX) {
        return 0;
    }
    return &_iob[fd];
}

/* Bind to the file service, clear the table and request its version. */
int sceFsInit(void)
{
    int delay;
    FsFile *file;

    sceSifInitRpc(0);
    for (;;) {
        if (sceSifBindRpc(&_cd, FS_SERVER, 0) < 0) {
            return -1;
        }
        if (_cd.serve) {
            break;
        }
        for (delay = SIF_BIND_DELAY; delay--;) {
            /* Wait for the file server. */
        }
    }
    for (file = _iob; file < &_iob[FS_MAX]; file++) {
        file->flags = 0;
    }
    sceSifWriteBackDCache(&_intr_data, EE_DMA_LINE);
    if (sceSifCallRpc(&_cd, FS_VERSION, 0, 0, 0, _rcv_data,
                      FS_VERSION_SIZE, 0, 0) < 0) {
        return FS_RPC_ERROR;
    }
    memcpy(_fsversion, _rcv_data, FS_VERSION_SIZE);
    _fs_init = 1;
    return 0;
}

/* Compare the server release with the linked library. */
static int _fs_version(void)
{
    const char *release = __ps2_klibinfo__ + FS_VERSION_OFFSET;

    return memcmp(_fsversion, release, FS_VERSION_SIZE);
}
/* Clear the initialization flag and cached file server version. */
int sceFsReset(void)
{
    _fs_init = 0;
    memset(_fsversion, 0, sizeof(_fsversion));
    return 0;
}

/* Open an IOP file and return its local slot number. */
int sceOpen(const char *name, int flags)
{
    FsOpen *request = (FsOpen *)_send_data;
    FsFile *file;
    int result, length;

    if (!_fs_init) {
        sceFsInit();
    }
    if (_fs_version()) {
        return FS_BAD_VERSION;
    }
    file = new_iob();
    if (!file) {
        return FS_NO_SLOT;
    }
    for (length = 0; length < FS_PATH; length++) {
        if (!(request->path[length] = name[length])) {
            break;
        }
    }
    if (length == FS_PATH) {
        length--;
        request->path[length] = 0;
    }
    request->flags = flags & FS_OPEN_MASK;
    if (sceSifCallRpc(&_cd, FS_OPEN, 0, _send_data, sizeof(int) + length + 1,
                      _rcv_data, sizeof(int), 0, 0) < 0) {
        return -1;
    }
    result = *(int *)UNCACHED(_rcv_data);
    if (result < 0) {
        file->flags = 0;
        return result;
    }
    file->fd = result;
    file->flags |= flags;
    return file - _iob;
}

/* Copy the first and last partial cache lines from the uncached reply. */
static void fs_read_intr(void *arg)
{
    SifReadEdges *edges = UNCACHED(arg);
    unsigned char *dst;
    int i;

    if (edges->firstSize > 0) {
        dst = edges->firstDst;
        for (i = 0; i < edges->firstSize; i++) {
            dst[i] = edges->first[i];
        }
    }
    if (edges->lastSize > 0) {
        dst = edges->lastDst;
        for (i = 0; i < edges->lastSize; i++) {
            dst[i] = edges->last[i];
        }
    }
}

/* Include the bytes before the first DMA quadword in the write packet. */
int sceWrite(int fd, const void *buf, int size)
{
    FsWrite *request = (FsWrite *)_send_data;
    int mode = 0;
    FsFile *file = get_iob(fd);
    int head, i;

    if (!_fs_init) {
        return -1;
    }
    if (!file || !file->flags) {
        return FS_BAD_FD;
    }
    request->fd = file->fd;
    request->size = size;
    request->buf = buf;
    if (!((u_int)buf & (EE_QWORD - 1))) {
        head = 0;
    } else {
        head = (((u_int)buf >> EE_QWORD_SHIFT) << EE_QWORD_SHIFT)
               + EE_QWORD - (u_int)buf;
    }
    if (head > size) {
        head = size;
    }
    if (file->flags & FS_ASYNC) {
        mode = SIF_RPC_NOWAIT;
    }
    if (!(file->flags & FS_NO_CACHE)) {
        sceSifWriteBackDCache(buf, size);
    }
    buf = UNCACHED(buf);
    request->headSize = head;
    for (i = 0; i < head; i++) {
        request->head[i] = ((const u_char *)buf)[i];
    }
    if (sceSifCallRpc(&_cd, FS_WRITE, mode, _send_data, sizeof(*request),
                      _rcv_data, sizeof(int), 0, 0) < 0) {
        return -1;
    }
    if (file->flags & FS_ASYNC) {
        return 0;
    }
    return _rcv_data[0];
}

/* FS_CHECK reports whether the RPC is busy. Other commands return zero for asynchronous files or the first reply word. */
int sceIoctl(int fd, int command, void *arg)
{
    FsFile *file = get_iob(fd);

    if (!_fs_init) {
        return -1;
    }
    if (!file || !file->flags) {
        return FS_BAD_FD;
    }
    if (command == FS_CHECK) {
        if (!sceSifCheckStatRpc(&_cd)) {
            *(int *)arg = 0;
        } else {
            *(int *)arg = 1;
        }
        return 0;
    }
    if (file->flags & FS_ASYNC) {
        return 0;
    }
    return _rcv_data[0];
}
