/* fs_private.h (file name and internal struct names are ours), private SIF file I/O RPC layouts. */
#ifndef FS_PRIVATE_H
#define FS_PRIVATE_H
#include "sif.h"

enum {
    FS_OPEN = 0,
    FS_CLOSE = 1,
    FS_READ = 2,
    FS_WRITE = 3,
    FS_SEEK = 4,

    FS_CHECK = 1,

    FS_BAD_FD = -9,
    FS_NO_SLOT = -19,

    FS_PATH = 1024,
    FS_EDGE_SIZE = 64,
    FS_MAX_FILES = 16,
    FS_SEND_WORDS = 272,
    FS_RCV_WORDS = 16,

    FS_ASYNC = 0x8000,
    FS_NO_CACHE = 0x20000000,
    FS_OPEN_MASK = 0x0fffffff,

    EE_QWORD = 16,
    EE_QWORD_SHIFT = 4
};

/* Our names for the file descriptor table entry and SIF RPC request/edge buffers. */
typedef struct {
    int fd;
    int flags;
    int pad[2];
} FsFile;

typedef struct {
    int flags;
    char path[FS_PATH];
} FsOpen;

typedef struct {
    int fd;
    int offset;
    int whence;
} FsSeek;

typedef struct {
    int firstSize;
    int lastSize;
    u_char *firstDst;
    u_char *lastDst;
    u_char first[FS_EDGE_SIZE];
    u_char last[FS_EDGE_SIZE];
} SifReadEdges;

typedef struct {
    int fd;
    u_int buf;
    int size;
    u_int edges;
} FsRead;

typedef struct {
    int fd;
    const void *buf;
    int size;
    int headSize;
    u_char head[EE_QWORD];
} FsWrite;

int sceFsInit(void);
int sceFsReset(void);
int sceOpen(const char *name, int flags);
int sceClose(int fd);
int sceLseek(int fd, int offset, int whence);
int sceRead(int fd, void *buf, int size);
int sceWrite(int fd, const void *buf, int size);
int sceIoctl(int fd, int command, void *arg);
#endif
