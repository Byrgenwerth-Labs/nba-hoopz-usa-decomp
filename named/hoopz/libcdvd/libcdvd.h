#ifndef LIBCDVD_H
#define LIBCDVD_H
#include "ee.h"

/* The RPC packet and command names are ours.
   guess: CD_CB_EXIT names the value that exits the callback loop. The shutdown code writes a different value. */
#define CD_READ_SERVER 0x80000595
#define CD_POWER_SERVER 0x80000596
#define CD_SEARCH_SERVER 0x80000597
#define CD_CHAIN_END 0xffffffff
enum {
    CD_SECTOR_SIZE = 2048, CD_MODE2_SIZE = 2328, CD_RAW_SIZE = 2340,
    CD_TOC_SIZE = 2064, CD_SHORT_TOC_SIZE = 1024
};
enum {
    CD_POWER_RETRY_LIMIT = 16,
    CD_POLL = 1, CD_CB_EXIT = 1, CD_POWER_OFF = 11, CD_NOT_READY = 6,
    CD_LEAD_IN = 150, CD_SECONDS = 60, CD_FRAMES = 75, CD_PATH = 256,
    CD_CHAIN_COUNT = 1, CD_CHAIN_ADDR = 2, CD_CHAIN_STRIDE = 3,
    CD_CHAIN_WORDS = 64 * CD_CHAIN_STRIDE, CD_IOP_ADDR = 1,
    CD_2048 = 0, CD_2328 = 1, CD_2340 = 2
};
enum {
    CD_CMD_SEARCH = 1, CD_CMD_READY, CD_CMD_CHAIN, CD_CMD_READ,
    CD_CMD_READ_IOP, CD_CMD_TOC = 8, CD_CMD_SEEK, CD_CMD_STANDBY,
    CD_CMD_STOP, CD_CMD_PAUSE
};
enum {
    CD_RPC_POWER = 1, CD_RPC_READ = 1, CD_RPC_TOC = 4, CD_RPC_SEEK, CD_RPC_STANDBY,
    CD_RPC_STOP, CD_RPC_PAUSE, CD_RPC_READ_IOP = 13, CD_RPC_READY,
    CD_RPC_CHAIN
};
enum {
    CD_CB_READ = 1, CD_CB_TOC = 3, CD_CB_SEEK, CD_CB_STANDBY,
    CD_CB_STOP, CD_CB_PAUSE
};
typedef struct {
    sceCdlFILE file;
    char name[CD_PATH];
    sceCdlFILE *dest;
} CdSearch;

typedef struct {
    u_int lbn, sectors;
    void *buffer;
    sceCdRMode mode;
    SifReadEdges *edges;
    u_int *position;
} CdRead;

typedef struct {
    u_int words[CD_CHAIN_WORDS + CD_CHAIN_STRIDE];
    sceCdRMode mode;
    u_int *position;
} CdChain;

typedef struct {
    void *buffer;
    u_int reserved[2];
} CdToc;

int sceCdSync(int mode);
void *sceCdCallback(CdlCB function);
void _Cdvd_cbLoop(void);
int sceCdInitEeCB(int priority, void *stack, int size);
sceCdlLOCCD *sceCdIntToPos(int lbn, sceCdlLOCCD *pos);
int sceCdPosToInt(sceCdlLOCCD *pos);
int sceCdSearchFile(sceCdlFILE *file, const char *name);
int sceCdNcmdDiskReady(void);
u_int sceCdGetReadPos(void);
int sceCdReadChain(const u_int *chain, sceCdRMode *mode);
int sceCdRead(u_int lbn, u_int sectors, void *buf, sceCdRMode *mode);
int sceCdReadIOPm(u_int lbn, u_int sectors, void *buf, sceCdRMode *mode);
int sceCdGetToc(unsigned char *toc);
int sceCdSeek(u_int lbn);
int sceCdStandby(void);
int sceCdStop(void);
int sceCdPause(void);

#define CD_S_SERVER 0x80000593
#define NULL ((void *)0)
int DeleteSema(int id);
typedef struct {
    u_char stat;
    u_char second;
    u_char minute;
    u_char hour;
    u_char pad;
    u_char day;
    u_char month;
    u_char year;
} sceCdCLOCK;
/* guess: The request and reply fields are named for how the callers use them. */
typedef struct {
    int result, version, driver, flags;
} CdInitReply;
typedef struct {
    u_int lbn, sectors;
    void *buf;
    u_int command;
    sceCdRMode mode;
} CdStreamRequest;

int sceCdStream(u_int lbn, u_int sectors, void *buf, u_int command, sceCdRMode *mode);
int _sceCdRI(u_char *id, u_int *status);
int _sceCdRM(u_char *model, u_int *status);

/* guess: Where the game has no declaration, the signatures follow the arguments and results used by callers. */
int sceCdSync(int mode);
int sceCdSyncS(int mode);
int sceCdInit(int mode);
int sceCdDiskReady(int mode);
int sceCdBreak(void);
int sceCdGetDiskType(void);
int sceCdStatus(void);
int sceCdGetError(void);
int sceCdMmode(int media);
int sceCdChangeThreadPriority(int priority);
int sceCdReadClock(sceCdCLOCK *clock);
int sceCdTrayReq(int mode, u_int *counter);
int sceCdStInit(u_int bufmax, u_int bankmax, u_int iop_bufaddr);
int sceCdStStart(u_int lbn, sceCdRMode *mode);
int sceCdStSeekF(u_int lbn);
int sceCdStSeek(u_int lbn);
int sceCdStStop(void);
int sceCdStRead(u_int sectors, u_int *buf, u_int mode, u_int *err);
int sceCdStPause(void);
int sceCdStResume(void);
int sceCdStStat(void);
#endif
