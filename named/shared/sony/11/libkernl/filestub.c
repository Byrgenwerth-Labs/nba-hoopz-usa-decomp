/* filestub.c (file name is ours), EE SIF file I/O RPC client. */
#include "fs_private.h"

/* Placed in .data to match libkernl (-G0) even when compiled under -G8. */
static int _fs_init = 0;
static u_int _send_data[FS_SEND_WORDS] __attribute__((aligned(CACHE_LINE)));
static int _rcv_data[FS_RCV_WORDS] __attribute__((aligned(CACHE_LINE)));
static SifReadEdges _intr_data __attribute__((aligned(CACHE_LINE)));
static FsFile _iob[FS_MAX_FILES];
static sceSifClientData _cd;

extern FsFile *new_iob(void);
extern FsFile *get_iob(int fd);

/* Reset the file I/O RPC initialization flag. */
int sceFsReset(void)
{
    _fs_init = 0;
    return 0;
}

/* Open a file on the IOP via SIF RPC and record its descriptor in the local table. */
int sceOpen(const char *name, int flags)
{
    FsOpen *req = (FsOpen *)_send_data;
    FsFile *file;
    int length;
    int result;

    if (!_fs_init) {
        sceFsInit();
    }
    file = new_iob();
    if (!file) {
        return FS_NO_SLOT;
    }
    for (length = 0; length < FS_PATH; length++) {
        if (!(req->path[length] = name[length])) {
            break;
        }
    }
    if (length == FS_PATH) {
        req->path[FS_PATH - 1] = 0;
        length--;
    }
    req->flags = flags & FS_OPEN_MASK;
    if (sceSifCallRpc(&_cd, FS_OPEN, 0, _send_data, length + sizeof(int) + 1,
                      _rcv_data, sizeof(int), NULL, NULL) < 0) {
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

/* Close an open file descriptor via SIF RPC and release its local slot. */
int sceClose(int fd)
{
    int *req = (int *)_send_data;
    FsFile *file = get_iob(fd);

    if (!_fs_init) {
        return -1;
    }
    if (!file || !file->flags) {
        return FS_BAD_FD;
    }
    *req = file->fd;
    if (sceSifCallRpc(&_cd, FS_CLOSE, 0, req, sizeof(*req),
                      _rcv_data, sizeof(int), NULL, NULL) < 0) {
        return -1;
    }
    file->flags = 0;
    return _rcv_data[0];
}

/* Reposition the file offset of an open file descriptor via SIF RPC. */
int sceLseek(int fd, int offset, int whence)
{
    FsSeek *req = (FsSeek *)_send_data;
    FsFile *file = get_iob(fd);
    int mode;

    if (!_fs_init) {
        return -1;
    }
    if (!file || !file->flags) {
        return FS_BAD_FD;
    }
    req->fd = file->fd;
    req->offset = offset;
    req->whence = whence;
    mode = 0;
    if (file->flags & FS_ASYNC) {
        mode = SIF_NOWAIT;
    }
    if (sceSifCallRpc(&_cd, FS_SEEK, mode, req, sizeof(*req),
                      _rcv_data, sizeof(int), NULL, NULL) < 0) {
        return -1;
    }
    if (file->flags & FS_ASYNC) {
        return 0;
    }
    return _rcv_data[0];
}

/* Copy unaligned leading and trailing read bytes from the uncached RPC edge buffer. */
static void fs_read_intr(void *arg)
{
    SifReadEdges *edges = UNCACHED(arg);
    u_char *dst;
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

/* Read bytes from an open file descriptor via SIF RPC, fixing unaligned edges in the callback. */
int sceRead(int fd, void *buf, int size)
{
    FsRead *req = (FsRead *)_send_data;
    FsFile *file = get_iob(fd);
    int mode;

    if (!_fs_init) {
        return -1;
    }
    if (!file || !file->flags) {
        return FS_BAD_FD;
    }
    req->fd = file->fd;
    req->buf = (u_int)buf;
    req->size = size;
    req->edges = (u_int)&_intr_data;
    mode = 0;
    if (file->flags & FS_ASYNC) {
        mode = SIF_NOWAIT;
    }
    if (!(file->flags & FS_NO_CACHE)) {
        sceSifWriteBackDCache(buf, size);
    }
    sceSifWriteBackDCache(&_intr_data, sizeof(_intr_data));
    sceSifWriteBackDCache(req, sizeof(*req));
    if (sceSifCallRpc(&_cd, FS_READ, mode, req, sizeof(*req),
                      _rcv_data, sizeof(int), fs_read_intr, &_intr_data) < 0) {
        return -1;
    }
    if (file->flags & FS_ASYNC) {
        return 0;
    }
    return _rcv_data[0];
}

/* Write bytes to an open file descriptor via SIF RPC, staging unaligned leading bytes in the request. */
int sceWrite(int fd, const void *buf, int size)
{
    FsWrite *req = (FsWrite *)_send_data;
    int mode = 0;
    FsFile *file = get_iob(fd);
    int head;
    int i;

    if (!_fs_init) {
        return -1;
    }
    if (!file || !file->flags) {
        return FS_BAD_FD;
    }
    req->fd = file->fd;
    req->size = size;
    req->buf = buf;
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
        mode |= SIF_NOWAIT;
    }
    if (!(file->flags & FS_NO_CACHE)) {
        sceSifWriteBackDCache(buf, size);
    }
    buf = UNCACHED(buf);
    req->headSize = head;
    for (i = 0; i < head; i++) {
        req->head[i] = ((const u_char *)buf)[i];
    }
    if (sceSifCallRpc(&_cd, FS_WRITE, mode, _send_data, sizeof(*req),
                      _rcv_data, sizeof(int), NULL, NULL) < 0) {
        return -1;
    }
    if (file->flags & FS_ASYNC) {
        return 0;
    }
    return _rcv_data[0];
}

/* Query the asynchronous RPC status for a file descriptor; other ioctl commands return the last status (guess). */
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
        if (!sceSifCheckStatRpc(&_cd.rpcd)) {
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
