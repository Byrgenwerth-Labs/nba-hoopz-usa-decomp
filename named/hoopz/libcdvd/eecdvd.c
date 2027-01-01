#include "libcdvd.h"

static char __ps2_libinfo__[16] = "PsIIlibcdvd 2020";

int CD_debug = 0;
static int scmd_sema_keep_cmd = 0;
static int ncmd_sema_keep_cmd = 0;
static int cb_thid = 0;
int ncmd_semid = -1;
int scmd_semid = -1;
int cb_semid = -1;
int c_cb_sem = 0;
int Init_seq = 0;
static int _icmd_bind = -1;
static int _sf_bind = -1;
static int _rd_bind = -1;
static int _ncmd_bind = -1;
static int _scmd_bind = -1;
static int _scmd_dr_bind = -1;
static int _scmd_bk_bind = -1;
static int _it_bind = -1;
static int stm_status = 0;
CdlCB sceCdCbfunc = 0;
int sceCdCbfunc_num = 0;
int sceCdCbfunc_number = 0;
sceCdRMode dum_mode = {0};
static int my_thid;
static struct ThreadParam my_th_info, cb_tp;

/* guess: The gaps between BSS symbols include DMA padding, so the array lengths are uncertain. */
static int ncmdrdata[128] DMA_ALIGN;
static sceSifClientData icmdcd;
static int func_num;
static int icmdrdata[16] DMA_ALIGN;
static CdSearch _sf_data DMA_ALIGN;
static int sfrdata[16] DMA_ALIGN;
static sceSifClientData cdrd, cdrdsf;
static SifReadEdges _rd_intr_data DMA_ALIGN;
static CdRead _rd_data DMA_ALIGN;
static CdChain _rdc_data DMA_ALIGN;
static u_int _Read_cur_pos DMA_ALIGN;
static CdToc _gt_data __attribute__((aligned(16)));
static u_char tocbf[CD_TOC_SIZE] DMA_ALIGN;
static u_int _lbn_prm;

static sceSifClientData cdrc, cdit, cddr;
static int scmdrdata[264] __attribute__((aligned(64)));
static int _i_mode __attribute__((aligned(16)));
static int _dr_mode __attribute__((aligned(16)));
static int _mmode __attribute__((aligned(16)));
static int _prio __attribute__((aligned(16)));
static int TrayReq __attribute__((aligned(16)));
static CdStreamRequest _rs_data __attribute__((aligned(16)));
static int PowerOffCB(void);

/* Replace the callback when the drive has no pending command. */
void *sceCdCallback(CdlCB function)
{
    CdlCB previous;

    if (sceCdSync(CD_POLL)) {
        return 0;
    }
    previous = sceCdCbfunc;
    sceCdCbfunc = function;
    return previous;
}

/* Record completion and signal the command semaphore. Notify the callback thread if one is registered. */
static void cd_callback(void *arg)
{
    sceCdCbfunc_num = *(int *)arg;
    sceCdCbfunc_number = sceCdCbfunc_num;
    if (Init_seq && sceCdCbfunc_num == CD_POWER_OFF) {
        sceCdCbfunc_num = 0;
        c_cb_sem = 0;
        return;
    }
    iSignalSema(ncmd_semid);
    if (cb_thid && sceCdCbfunc) {
        iSignalSema(cb_semid);
    } else {
        c_cb_sem = 0;
    }
    sceCdCbfunc_num = 0;
}

/* Dispatch completed commands on the callback thread. */
void _Cdvd_cbLoop(void)
{
    for (;;) {
        WaitSema(cb_semid);
        /* This build tests 1 here, although cdvd_exit stores -1. */
        if (sceCdCbfunc_num == CD_CB_EXIT) {
            c_cb_sem = 0;
            ExitThread();
        }
        if (CD_debug > 0) {
            printf("sceCdCbfunc= %d sceCdCbfunc_num= %d\n",
                   (int)sceCdCbfunc, sceCdCbfunc_number);
        }
        if (sceCdCbfunc && sceCdCbfunc_number) {
            sceCdCbfunc(sceCdCbfunc_number);
        }
        if (sceCdCbfunc_number == CD_POWER_OFF) {
            PowerOffCB();
        }
        c_cb_sem = 0;
    }
}

/* Start the callback thread or change its priority if already running. */
int sceCdInitEeCB(int priority, void *stack, int size)
{
    int created;

    created = 1;
    if (cb_thid == 0) {
        my_thid = GetThreadId();
        ReferThreadStatus(my_thid, &my_th_info);
        cb_tp.stackSize = size;
        cb_tp.gpReg = &_gp;
        cb_tp.entry = _Cdvd_cbLoop;
        cb_tp.stack = stack;
        cb_tp.initPriority = priority;
        cb_thid = CreateThread(&cb_tp);
        StartThread(cb_thid, 0);
    } else {
        ChangeThreadPriority(cb_thid, priority);
        created = 0;
    }
    return created;
}

/* Restore partial cache lines before delivering the read completion. */
static void cd_read_intr(void *arg)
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
    cd_callback(&sceCdCbfunc_num);
}

/* Create two command locks and an initially empty callback semaphore. */
static void cmd_sem_init(void)
{
    struct SemaParam sem;

    if (ncmd_semid == -1 || scmd_semid == -1) {
        sem.option = 0;
        sem.maxCount = sem.initCount = 1;
        ncmd_semid = CreateSema(&sem);
        scmd_semid = CreateSema(&sem);
        sem.initCount = 0;
        cb_semid = CreateSema(&sem);
        c_cb_sem = 0;
    }
}

/* Release all three semaphores after notifying the callback thread. */
static void cdvd_exit(void)
{
    if (cb_thid) {
        sceCdCbfunc_num = -1;
        SignalSema(cb_semid);
    }
    DeleteSema(ncmd_semid);
    DeleteSema(scmd_semid);
    DeleteSema(cb_semid);
}

#define TO_BCD(n) ((((n) / 10) << 4) + (n) % 10)
#define FROM_BCD(n) (((n) >> 4) * 10 + ((n) & 15))

/* Convert an LBN to the BCD minute, second and sector including lead-in. */
sceCdlLOCCD *sceCdIntToPos(int lbn, sceCdlLOCCD *pos)
{
    lbn += CD_LEAD_IN;
    pos->sector = TO_BCD(lbn % CD_FRAMES);
    lbn /= CD_FRAMES;
    pos->second = TO_BCD(lbn % CD_SECONDS);
    lbn /= CD_SECONDS;
    pos->minute = TO_BCD(lbn);
    return pos;
}

/* Convert a BCD disc position to a logical block number. */
int sceCdPosToInt(sceCdlLOCCD *pos)
{
    return (FROM_BCD(pos->minute) * CD_SECONDS + FROM_BCD(pos->second))
           * CD_FRAMES + FROM_BCD(pos->sector) - CD_LEAD_IN;
}

/* Request the next power-off notification from the IOP. */
static int PowerOffCB(void)
{
    int delay, retries;

    sceSifInitRpc(0);
    if (_icmd_bind < 0) {
        retries = 0;
        for (;;) {
            if (sceSifBindRpc(&icmdcd, CD_POWER_SERVER, 0) < 0) {
                if (CD_debug > 0) {
                    printf("Libcdvd bind err PowerOffCB\n");
                }
                for (delay = SIF_BIND_DELAY; delay--;) {
                    /* Retry a failed bind. */
                }
            } else {
                if (icmdcd.serve) {
                    _icmd_bind = 0;
                    break;
                }
                for (delay = SIF_BIND_DELAY; delay--;) {
                    /* Wait for the power-off server. */
                }
                if (retries++ > CD_POWER_RETRY_LIMIT) {
                    return 0;
                }
            }
        }
    }
    func_num = CD_POWER_OFF;
    if (sceSifCallRpc(&icmdcd, CD_RPC_POWER, SIF_RPC_NOWAIT, 0, 0,
                      0, 0, cd_callback, &func_num) < 0) {
        return 0;
    }
    return 1;
}

/* Look up a path on the disc and copy the uncached file record back. */
int sceCdSearchFile(sceCdlFILE *file, const char *name)
{
    int i, delay, result;

    cmd_sem_init();
    result = PollSema(ncmd_semid);
    if (ncmd_semid != result) {
        return 0;
    }
    ncmd_sema_keep_cmd = CD_CMD_SEARCH;
    ReferThreadStatus(my_thid, &my_th_info);
    if (sceCdSync(CD_POLL)) {
        SignalSema(ncmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (_sf_bind < 0) {
        for (;;) {
            if (sceSifBindRpc(&cdrdsf, CD_SEARCH_SERVER, 0) < 0) {
                if (CD_debug > 0) {
                    printf("Libcdvd bind err CdSearchFile\n");
                }
                for (delay = SIF_BIND_DELAY; delay--;) {
                    /* Retry after a bind error. */
                }
                continue;
            }
            if (cdrdsf.serve) {
                _sf_bind = 0;
                break;
            }
            for (delay = SIF_BIND_DELAY; delay--;) {
                /* Wait for the server. */
            }
        }
    }
    for (i = 0; i < CD_PATH; i++) {
        if (!(_sf_data.name[i] = name[i])) {
            break;
        }
    }
    if (i == CD_PATH) {
        _sf_data.name[CD_PATH - 1] = 0;
    }
    _sf_data.dest = &_sf_data.file;
    if (CD_debug > 0) {
        printf("ee call cmd search %s\n", _sf_data.name);
    }
    sceSifWriteBackDCache(&_sf_data, sizeof(_sf_data));
    if (sceSifCallRpc(&cdrdsf, 0, 0, &_sf_data, sizeof(_sf_data),
                      sfrdata, sizeof(int), 0, 0) < 0) {
        SignalSema(ncmd_semid);
        return 0;
    }
    memcpy(file, UNCACHED(&_sf_data.file), sizeof(*file));
    if (CD_debug > 0) {
        printf("search name %s\n", file->name);
    }
    if (CD_debug > 0) {
        printf("search size %d\n", file->size);
    }
    if (CD_debug > 0) {
        printf("search loc lbn %d\n", file->lsn);
    }
    result = *(int *)UNCACHED(sfrdata);
    SignalSema(ncmd_semid);
    return result;
}

/* Lock the normal command channel and bind its RPC server on first use. */
static int ncmd_prechk(int command)
{
    int delay, id;

    cmd_sem_init();
    id = PollSema(ncmd_semid);
    if (ncmd_semid != id) {
        if (CD_debug > 0) {
            printf("Ncmd fail sema cur_cmd:%d keep_cmd:%d\n",
                   command, ncmd_sema_keep_cmd);
        }
        return 0;
    }
    ncmd_sema_keep_cmd = command;
    ReferThreadStatus(my_thid, &my_th_info);
    if (sceCdSync(CD_POLL)) {
        SignalSema(ncmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (_rd_bind < 0) {
        for (;;) {
            if (sceSifBindRpc(&cdrd, CD_READ_SERVER, 0) < 0) {
                if (CD_debug > 0) {
                    printf("Libcdvd bind err N CMD\n");
                }
                for (delay = SIF_BIND_DELAY; delay--;) {
                    /* Retry a failed bind. */
                }
                continue;
            }
            if (cdrd.serve) {
                _rd_bind = 0;
                break;
            }
            for (delay = SIF_BIND_DELAY; delay--;) {
                /* Wait for the command server. */
            }
        }
    }
    return 1;
}

/* Query readiness on the normal command channel. */
int sceCdNcmdDiskReady(void)
{
    if (!ncmd_prechk(CD_CMD_READY)) {
        return 0;
    }
    if (sceSifCallRpc(&cdrd, CD_RPC_READY, 0, 0, 0, ncmdrdata,
                      sizeof(int), 0, 0) < 0) {
        SignalSema(ncmd_semid);
        return 0;
    }
    SignalSema(ncmd_semid);
    return *(int *)UNCACHED(ncmdrdata);
}

/* Return the DMA progress word while a read is outstanding. */
u_int sceCdGetReadPos(void)
{
    if (sceCdCbfunc_num == CD_CB_READ) {
        return *(u_int *)UNCACHED(&_Read_cur_pos);
    }
    return 0;
}

/* Submit a terminated sequence of LBN, count and address triples. */
int sceCdReadChain(const u_int *chain, sceCdRMode *mode)
{
    int i, end, sectorSize;

    if (sceCdNcmdDiskReady() == CD_NOT_READY) {
        return 0;
    }
    if (!ncmd_prechk(CD_CMD_CHAIN)) {
        return 0;
    }
    if (CD_debug > 0) {
        printf("call CdReadChain cmd 0\n");
    }
    for (i = 0; i < CD_CHAIN_WORDS; i++) {
        if (*chain == CD_CHAIN_END) {
            break;
        }
        _rdc_data.words[i] = *chain++;
    }
    end = (i / CD_CHAIN_STRIDE) * CD_CHAIN_STRIDE;
    _rdc_data.words[end] = CD_CHAIN_END;
    _rdc_data.words[end + CD_CHAIN_COUNT] = CD_CHAIN_END;
    _rdc_data.words[end + CD_CHAIN_ADDR] = CD_CHAIN_END;
    _rdc_data.mode.trycount = mode->trycount;
    _rdc_data.mode.spindlctrl = mode->spindlctrl;
    _rdc_data.mode.datapattern = mode->datapattern;
    _rdc_data.position = &_Read_cur_pos;
    switch (mode->datapattern) {
    case CD_2048:
        sectorSize = CD_SECTOR_SIZE;
        break;
    case CD_2328:
        sectorSize = CD_MODE2_SIZE;
        break;
    case CD_2340:
        sectorSize = CD_RAW_SIZE;
        break;
    default:
        sectorSize = CD_SECTOR_SIZE;
        break;
    }
    _Read_cur_pos = 0;
    if (CD_debug > 0) {
        printf("call CdReadChain cmd 1\n");
    }
    /* Start on the count word of each triple. The address follows it. */
    for (i = CD_CHAIN_COUNT; i < end; i += CD_CHAIN_STRIDE) {
        if (!(_rdc_data.words[i + 1] & CD_IOP_ADDR)) {
            if (CD_debug > 0) {
                printf("sceSifWriteBackDCache addr= 0x%08x size= %d\n",
                       _rdc_data.words[i + 1], _rdc_data.words[i] * sectorSize);
            }
            sceSifWriteBackDCache((void *)_rdc_data.words[i + 1],
                                  _rdc_data.words[i] * sectorSize);
        }
    }
    /* This version uses the single-read request size here. */
    sceSifWriteBackDCache(&_rdc_data, sizeof(_rd_data));
    sceSifWriteBackDCache(&_Read_cur_pos, sizeof(_Read_cur_pos));
    if (CD_debug > 0) {
        printf("call CdReadChain cmd 2\n");
    }
    c_cb_sem = 1;
    sceCdCbfunc_num = CD_CB_READ;
    if (sceSifCallRpc(&cdrd, CD_RPC_CHAIN, SIF_RPC_NOWAIT,
                      &_rdc_data, sizeof(_rdc_data), 0, 0,
                      cd_callback, &sceCdCbfunc_num) < 0) {
        sceCdCbfunc_num = 0;
        c_cb_sem = 0;
        SignalSema(ncmd_semid);
        return 0;
    }
    if (CD_debug > 0) {
        printf("cdread end\n");
    }
    SignalSema(ncmd_semid);
    return 1;
}

/* Start an EE read with unaligned edge handling and a progress word. */
int sceCdRead(u_int lbn, u_int sectors, void *buf, sceCdRMode *mode)
{
    int size;

    if (sceCdNcmdDiskReady() == CD_NOT_READY) {
        return 0;
    }
    if (!ncmd_prechk(CD_CMD_READ)) {
        return 0;
    }
    _rd_data.lbn = lbn;
    _rd_data.sectors = sectors;
    _rd_data.buffer = buf;
    _rd_data.mode.trycount = mode->trycount;
    _rd_data.mode.spindlctrl = mode->spindlctrl;
    _rd_data.mode.datapattern = mode->datapattern;
    _rd_data.edges = &_rd_intr_data;
    _rd_data.position = &_Read_cur_pos;
    switch (mode->datapattern) {
    case CD_2048:
        size = sectors * CD_SECTOR_SIZE;
        break;
    case CD_2328:
        size = sectors * CD_MODE2_SIZE;
        break;
    case CD_2340:
        size = sectors * CD_RAW_SIZE;
        break;
    default:
        size = sectors * CD_SECTOR_SIZE;
        break;
    }
    _Read_cur_pos = 0;
    sceSifWriteBackDCache(buf, size);
    sceSifWriteBackDCache(&_rd_intr_data, sizeof(_rd_intr_data));
    sceSifWriteBackDCache(&_rd_data, sizeof(_rd_data));
    sceSifWriteBackDCache(&_Read_cur_pos, sizeof(_Read_cur_pos));
    if (CD_debug > 0) {
        printf("call cdread cmd\n");
    }
    sceCdCbfunc_num = CD_CB_READ;
    c_cb_sem = 1;
    if (sceSifCallRpc(&cdrd, CD_RPC_READ, SIF_RPC_NOWAIT,
                      &_rd_data, sizeof(_rd_data), 0, 0,
                      cd_read_intr, &_rd_intr_data) < 0) {
        sceCdCbfunc_num = 0;
        c_cb_sem = 0;
        SignalSema(ncmd_semid);
        return 0;
    }
    if (CD_debug > 0) {
        printf("cdread end\n");
    }
    SignalSema(ncmd_semid);
    return 1;
}

/* Read sectors directly into IOP memory. */
int sceCdReadIOPm(u_int lbn, u_int sectors, void *buf, sceCdRMode *mode)
{
    if (sceCdNcmdDiskReady() == CD_NOT_READY) {
        return 0;
    }
    if (!ncmd_prechk(CD_CMD_READ_IOP)) {
        return 0;
    }
    _rd_data.lbn = lbn;
    _rd_data.sectors = sectors;
    _rd_data.buffer = buf;
    _rd_data.mode.trycount = mode->trycount;
    _rd_data.mode.spindlctrl = mode->spindlctrl;
    _rd_data.mode.datapattern = mode->datapattern;
    _rd_data.edges = &_rd_intr_data;
    _rd_data.position = &_Read_cur_pos;
    sceSifWriteBackDCache(&_rd_data, sizeof(_rd_data));
    sceCdCbfunc_num = CD_CB_READ;
    c_cb_sem = 1;
    if (sceSifCallRpc(&cdrd, CD_RPC_READ_IOP, SIF_RPC_NOWAIT,
                      &_rd_data, sizeof(_rd_data), 0, 0,
                      cd_callback, &sceCdCbfunc_num) < 0) {
        sceCdCbfunc_num = 0;
        c_cb_sem = 0;
        SignalSema(ncmd_semid);
        return 0;
    }
    if (CD_debug > 0) {
        printf("cdread end\n");
    }
    SignalSema(ncmd_semid);
    return 1;
}

/* Fetch the table of contents and choose its length from the IOP reply. */
int sceCdGetToc(unsigned char *toc)
{
    int result;

    if (!ncmd_prechk(CD_CMD_TOC)) {
        return 0;
    }
    _gt_data.buffer = tocbf;
    sceSifWriteBackDCache(tocbf, sizeof(tocbf));
    sceSifWriteBackDCache(&_gt_data, sizeof(_gt_data));
    sceCdCbfunc_num = CD_CB_TOC;
    if (sceSifCallRpc(&cdrd, CD_RPC_TOC, 0, &_gt_data, sizeof(_gt_data),
                      ncmdrdata, 2 * sizeof(int), 0, 0) < 0) {
        sceCdCbfunc_num = 0;
        SignalSema(ncmd_semid);
        return 0;
    }
    sceCdCbfunc_num = 0;
    result = ncmdrdata[0];
    if (!ncmdrdata[1]) {
        memcpy(toc, UNCACHED(tocbf), CD_SHORT_TOC_SIZE);
    } else {
        memcpy(toc, UNCACHED(tocbf), sizeof(tocbf));
    }
    SignalSema(ncmd_semid);
    return result;
}

/* Seek to the requested logical block. */
int sceCdSeek(u_int lbn)
{
    if (sceCdNcmdDiskReady() == CD_NOT_READY) {
        return 0;
    }
    if (!ncmd_prechk(CD_CMD_SEEK)) {
        return 0;
    }
    _lbn_prm = lbn;
    sceSifWriteBackDCache(&_lbn_prm, sizeof(_lbn_prm));
    sceCdCbfunc_num = CD_CB_SEEK;
    c_cb_sem = 1;
    if (sceSifCallRpc(&cdrd, CD_RPC_SEEK, SIF_RPC_NOWAIT,
                      &_lbn_prm, sizeof(_lbn_prm), 0, 0,
                      cd_callback, &sceCdCbfunc_num) < 0) {
        sceCdCbfunc_num = 0;
        c_cb_sem = 0;
        SignalSema(ncmd_semid);
        return 0;
    }
    SignalSema(ncmd_semid);
    return 1;
}

/* Place the drive on standby. */
int sceCdStandby(void)
{
    if (sceCdNcmdDiskReady() == CD_NOT_READY) {
        return 0;
    }
    if (!ncmd_prechk(CD_CMD_STANDBY)) {
        return 0;
    }
    sceCdCbfunc_num = CD_CB_STANDBY;
    c_cb_sem = 1;
    if (sceSifCallRpc(&cdrd, CD_RPC_STANDBY, SIF_RPC_NOWAIT,
                      0, 0, 0, 0,
                      cd_callback, &sceCdCbfunc_num) < 0) {
        sceCdCbfunc_num = 0;
        c_cb_sem = 0;
        SignalSema(ncmd_semid);
        return 0;
    }
    SignalSema(ncmd_semid);
    return 1;
}

/* Stop the drive. */
int sceCdStop(void)
{
    if (sceCdNcmdDiskReady() == CD_NOT_READY) {
        return 0;
    }
    if (!ncmd_prechk(CD_CMD_STOP)) {
        return 0;
    }
    sceCdCbfunc_num = CD_CB_STOP;
    c_cb_sem = 1;
    if (sceSifCallRpc(&cdrd, CD_RPC_STOP, SIF_RPC_NOWAIT,
                      0, 0, 0, 0,
                      cd_callback, &sceCdCbfunc_num) < 0) {
        sceCdCbfunc_num = 0;
        c_cb_sem = 0;
        SignalSema(ncmd_semid);
        return 0;
    }
    SignalSema(ncmd_semid);
    return 1;
}

/* Pause disc access. */
int sceCdPause(void)
{
    if (sceCdNcmdDiskReady() == CD_NOT_READY) {
        return 0;
    }
    if (!ncmd_prechk(CD_CMD_PAUSE)) {
        return 0;
    }
    sceCdCbfunc_num = CD_CB_PAUSE;
    c_cb_sem = 1;
    if (sceSifCallRpc(&cdrd, CD_RPC_PAUSE, SIF_RPC_NOWAIT,
                      0, 0, 0, 0,
                      cd_callback, &sceCdCbfunc_num) < 0) {
        sceCdCbfunc_num = 0;
        c_cb_sem = 0;
        SignalSema(ncmd_semid);
        return 0;
    }
    SignalSema(ncmd_semid);
    return 1;
}

#define S_REPLY(i) (*(int *)UNCACHED(&scmdrdata[i]))
#define N_REPLY(i) (*(int *)UNCACHED(&ncmdrdata[i]))
enum {
    CD_INIT_SERVICE = 0x80000592, CD_READY_SERVICE = 0x8000059a,
    CD_VERSION_SKIP = 0xff, CD_VERSION_DEBUG = 0xfe, CD_MIN_MAJOR = 2,
    CD_INIT = 0, CD_NODISC = 1, CD_EXIT = 5, CD_READY_EX = 8, CD_RETRY_DELAY = 0x100000,
    CD_CHECK_TYPE = 1, CD_CHECK_STATUS, CD_CHECK_ERROR, CD_CHECK_RI, CD_CHECK_RM,
    CD_CHECK_CLOCK = 15, CD_CHECK_TRAY = 26, CD_CHECK_BREAK = 30,
    CD_CLOCK = 1, CD_TYPE = 3, CD_ERROR, CD_TRAY, CD_RI, CD_STATUS = 12,
    CD_BREAK = 22, CD_RM = 26, CD_MMODE = 34, CD_PRIORITY = 35,
    CD_BREAK_CALLBACK = 8, CD_CHECK_STREAM = 15, CD_STREAM = 9, CD_STREAM_READ = 2,
    
    CD_STREAM_START = 1, CD_STREAM_STOP = 3, CD_STREAM_SEEK, CD_STREAM_INIT,
    CD_STREAM_STAT, CD_STREAM_PAUSE, CD_STREAM_RESUME, CD_STREAM_SEEKF
};

/* Wait for a normal command and its callback, or report whether either is busy. */
int sceCdSync(int mode)
{
    if (!mode) {
        if (CD_debug > 0) {
            printf("N cmd wait\n");
        }
        while (c_cb_sem || sceSifCheckStatRpc(&cdrd))
            ;
    } else if (c_cb_sem || sceSifCheckStatRpc(&cdrd)) {
        return 1;
    }
    return 0;
}

/* Poll or drain the synchronous command channel. */
int sceCdSyncS(int mode)
{
    if (!mode) {
        if (CD_debug > 0) {
            printf("S cmd wait\n");
        }
        while (sceSifCheckStatRpc(&cdrc))
            ;
        return 0;
    }
    return sceSifCheckStatRpc(&cdrc);
}

/* Claim the synchronous channel and bind its command server. */
static int scmd_prechk(int command)
{
    int delay, id;

    cmd_sem_init();
    id = PollSema(scmd_semid);
    if (scmd_semid != id) {
        if (CD_debug > 0) {
            printf("Scmd fail sema cur_cmd:%d keep_cmd:%d\n",
                   command, scmd_sema_keep_cmd);
        }
        return 0;
    }
    scmd_sema_keep_cmd = command;
    ReferThreadStatus(my_thid, &my_th_info);
    if (sceCdSyncS(CD_POLL)) {
        SignalSema(scmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (_scmd_bind < 0) {
        for (;;) {
            if (sceSifBindRpc(&cdrc, CD_S_SERVER, 0) < 0) {
                if (CD_debug > 0) {
                    printf("Libcdvd bind err S cmd\n");
                }
                for (delay = SIF_BIND_DELAY; delay--;) {
                    /* Retry a failed bind. */
                }
                continue;
            }
            if (cdrc.serve) {
                _scmd_bind = 0;
                break;
            }
            for (delay = SIF_BIND_DELAY; delay--;) {
                /* Wait for the command server. */
            }
        }
    }
    return 1;
}

/* Bind the initialization service, check the IOP versions and set up callbacks. */
int sceCdInit(int mode)
{
    static int c_cnt = 0;
    int error, delay, result, version, driver, flags;
    CdInitReply *reply;
    if (sceCdSyncS(CD_POLL)) {
        return 0;
    }
    sceSifInitRpc(0);
    my_thid = GetThreadId();
    Init_seq = 1;
    _icmd_bind = -1;
    _sf_bind = -1;
    _rd_bind = -1;
    _ncmd_bind = -1;
    _scmd_bind = -1;
    _scmd_dr_bind = -1;
    _scmd_bk_bind = -1;
    c_cnt++;
    _it_bind = -1;
    for (;;) {
        error = sceSifBindRpc(&cdit, CD_INIT_SERVICE, 0);
        if (error < 0) {
            if (CD_debug > 0) {
                printf("Libcdvd bind err %d CD_Init %d\n", error, c_cnt);
            }
            for (delay = CD_RETRY_DELAY; delay--; )
                ;
            continue;
        }
        if (cdit.serve) {
            reply = (CdInitReply *)scmdrdata;
            _i_mode = mode;
            _it_bind = 0;
            sceSifWriteBackDCache(&_i_mode, sizeof(_i_mode));
            if (sceSifCallRpc(&cdit, 0, 0, &_i_mode, sizeof(_i_mode),
                              reply, sizeof(*reply), NULL, NULL) < 0) {
                Init_seq = 0;
                return 0;
            }
        } else {
            for (delay = CD_RETRY_DELAY; delay--; )
                ;
            continue;
        }
        break;
    }
    version = *(int *)UNCACHED(&reply->version);
    driver = *(int *)UNCACHED(&reply->driver);
    flags = *(int *)UNCACHED(&reply->flags);
    result = 1;
    if (flags != CD_VERSION_SKIP) {
        if (flags == CD_VERSION_DEBUG)
            CD_debug = 1;
        else if (version / 256 < CD_MIN_MAJOR || driver / 256 < CD_MIN_MAJOR)
            result = 2;
    }
    Init_seq = 0;
    switch (mode) {
    case CD_EXIT:
        if (CD_debug > 0) {
            printf("Libcdvd Exit\n");
        }
        cdvd_exit();
        ncmd_semid = -1;
        scmd_semid = -1;
        cb_semid = -1;
        break;
    case CD_INIT:
    case CD_NODISC:
    default:
        cmd_sem_init();
        PowerOffCB();
    }
    return result;
}

/* Bind the drive-ready service on first use and return its status. */
int sceCdDiskReady(int mode)
{
    int delay, result;
    if (CD_debug > 0) {
        printf("DiskReady 0\n");
    }
    cmd_sem_init();
    result = PollSema(scmd_semid);
    if (scmd_semid != result) {
        return CD_NOT_READY;
    }
    if (sceCdSyncS(CD_POLL)) {
        SignalSema(scmd_semid);
        return mode != CD_READY_EX ? CD_NOT_READY : -1;
    }
    sceSifInitRpc(0);
    if (_scmd_dr_bind < 0) {
        for (;;) {
            if (sceSifBindRpc(&cddr, CD_READY_SERVICE, 0) < 0) {
                if (CD_debug > 0) {
                    printf("Libcdvd bind err CdDiskReady\n");
                }
                for (delay = CD_RETRY_DELAY; delay--; )
                    ;
                continue;
            }
            if (cddr.serve) {
                _scmd_dr_bind = 0;
                break;
            }
            for (delay = CD_RETRY_DELAY; delay--; )
                ;
        }
    }
    _dr_mode = mode;
    sceSifWriteBackDCache(&_dr_mode, sizeof(_dr_mode));
    if (sceSifCallRpc(&cddr, 0, 0, &_dr_mode, sizeof(_dr_mode), scmdrdata, 4, NULL, NULL) < 0) {
        SignalSema(scmd_semid);
        return mode != CD_READY_EX ? CD_NOT_READY : -1;
    }
    if (CD_debug > 0) {
        printf("DiskReady ended\n");
    }
    SignalSema(scmd_semid);
    return S_REPLY(0);
}

/* Request cancellation of the current command. */
int sceCdBreak(void)
{
    if (!scmd_prechk(CD_CHECK_BREAK)) {
        return 0;
    }
    sceCdCbfunc_num = CD_BREAK_CALLBACK;
    if (sceSifCallRpc(&cdrc, CD_BREAK, 0, NULL, 0, scmdrdata, 4, NULL, NULL) < 0) {
        SignalSema(scmd_semid);
        sceCdCbfunc_num = 0;
        return 0;
    }
    sceCdCbfunc_num = 0;
    SignalSema(scmd_semid);
    return S_REPLY(0);
}

/* Read the media type. */
int sceCdGetDiskType(void)
{
    if (!scmd_prechk(CD_CHECK_TYPE)) {
        return 0;
    }
    if (sceSifCallRpc(&cdrc, CD_TYPE, 0, NULL, 0, scmdrdata, 4, NULL, NULL) < 0) {
        SignalSema(scmd_semid);
        return 0;
    }
    SignalSema(scmd_semid);
    return S_REPLY(0);
}

/* Fetch the current drive status. */
int sceCdStatus(void)
{
    int result;
    if (!scmd_prechk(CD_CHECK_STATUS)) {
        return -1;
    }
    if (sceSifCallRpc(&cdrc, CD_STATUS, 0, NULL, 0, scmdrdata, 4, NULL, NULL) < 0) {
        SignalSema(scmd_semid);
        return -1;
    }
    result = S_REPLY(0);
    SignalSema(scmd_semid);
    if (CD_debug > 1) {
        printf("status called\n");
    }
    return result;
}

/* Fetch the last drive error. */
int sceCdGetError(void)
{
    if (!scmd_prechk(CD_CHECK_ERROR)) {
        return -1;
    }
    if (sceSifCallRpc(&cdrc, CD_ERROR, 0, NULL, 0, scmdrdata, 4, NULL, NULL) < 0) {
        SignalSema(scmd_semid);
        return -1;
    }
    SignalSema(scmd_semid);
    return S_REPLY(0);
}

/* Copy the eight-byte identifier and status from the reply. */
int _sceCdRI(u_char *id, u_int *status)
{
    int result;
    if (!scmd_prechk(CD_CHECK_RI)) {
        return 0;
    }
    if (sceSifCallRpc(&cdrc, CD_RI, 0, NULL, 0, scmdrdata, 16, NULL, NULL) < 0) {
        SignalSema(scmd_semid);
        return 0;
    }
    memcpy(id, UNCACHED(&scmdrdata[2]), 8);
    *status = S_REPLY(1);
    result = S_REPLY(0);
    SignalSema(scmd_semid);
    return result;
}

/* Copy the sixteen-byte model data and status from the reply. */
int _sceCdRM(u_char *model, u_int *status)
{
    int result;
    if (!scmd_prechk(CD_CHECK_RM)) {
        return 0;
    }
    if (sceSifCallRpc(&cdrc, CD_RM, 0, NULL, 0, scmdrdata, 24, NULL, NULL) < 0) {
        SignalSema(scmd_semid);
        return 0;
    }
    memcpy(model, UNCACHED(&scmdrdata[2]), 16);
    *status = S_REPLY(1);
    result = S_REPLY(0);
    SignalSema(scmd_semid);
    return result;
}

/* Select the drive media mode. */
int sceCdMmode(int media)
{
    int result;
    if (!scmd_prechk(CD_MMODE)) {
        return 0;
    }
    _mmode = media;
    sceSifWriteBackDCache(&_mmode, sizeof(_mmode));
    if (sceSifCallRpc(&cdrc, CD_MMODE, 0, &_mmode, sizeof(_mmode), scmdrdata, 4, NULL, NULL) < 0) {
        SignalSema(scmd_semid);
        return 0;
    }
    result = S_REPLY(0);
    SignalSema(scmd_semid);
    return result;
}

/* Set the IOP command thread priority. */
int sceCdChangeThreadPriority(int priority)
{
    int result;
    if (!scmd_prechk(CD_PRIORITY)) {
        return 0;
    }
    _prio = priority;
    sceSifWriteBackDCache(&_prio, sizeof(_prio));
    if (sceSifCallRpc(&cdrc, CD_PRIORITY, 0, &_prio, sizeof(_prio), scmdrdata, 4, NULL, NULL) < 0) {
        SignalSema(scmd_semid);
        return 0;
    }
    result = S_REPLY(0);
    SignalSema(scmd_semid);
    return result;
}

/* Copy the real-time clock from the uncached reply. */
int sceCdReadClock(sceCdCLOCK *clock)
{
    int result;
    if (!scmd_prechk(CD_CHECK_CLOCK)) {
        return 0;
    }
    if (CD_debug > 0) {
        printf("Libcdvd call Clock read 1\n");
    }
    if (sceSifCallRpc(&cdrc, CD_CLOCK, 0, NULL, 0, scmdrdata, 16, NULL, NULL) < 0) {
        SignalSema(scmd_semid);
        return 0;
    }
    memcpy(clock, UNCACHED(&scmdrdata[1]), sizeof(*clock));
    if (CD_debug > 0) {
        printf("Libcdvd call Clock read 2\n");
    }
    result = S_REPLY(0);
    SignalSema(scmd_semid);
    return result;
}

/* Issue a tray command and optionally report the tray counter. */
int sceCdTrayReq(int mode, u_int *counter)
{
    int result;
    if (!scmd_prechk(CD_CHECK_TRAY)) {
        return -1;
    }
    TrayReq = mode;
    sceSifWriteBackDCache(&TrayReq, sizeof(TrayReq));
    if (sceSifCallRpc(&cdrc, CD_TRAY, 0, &TrayReq, sizeof(TrayReq), scmdrdata, 8, NULL, NULL) < 0) {
        SignalSema(scmd_semid);
        return -1;
    }
    if (counter)
        *counter = S_REPLY(1);
    result = S_REPLY(0);
    SignalSema(scmd_semid);
    return result;
}

/* Configure the IOP streaming buffer. */
int sceCdStInit(u_int bufmax, u_int bankmax, u_int iop_bufaddr)
{
    stm_status = 0;
    return sceCdStream(bufmax, bankmax, (void *)iop_bufaddr, CD_STREAM_INIT, &dum_mode);
}

/* Begin reading at a logical block. */
int sceCdStStart(u_int lbn, sceCdRMode *mode)
{
    stm_status = 1;
    return sceCdStream(lbn, 0, NULL, CD_STREAM_START, mode);
}

/* Change the streaming position. */
int sceCdStSeek(u_int lbn)
{
    return sceCdStream(lbn, 0, NULL, CD_STREAM_SEEK, &dum_mode);
}

/* Disable further reads and stop the stream. */
int sceCdStStop(void)
{
    stm_status = 0;
    return sceCdStream(0, 0, NULL, CD_STREAM_STOP, &dum_mode);
}

/* Read once or repeat until all sectors arrive or an error returns no sectors. */
int sceCdStRead(u_int sectors, u_int *buf, u_int mode, u_int *err)
{
    u_int total, count, status, lastError;
    int reply;
    if (CD_debug > 0) {
        printf("sceCdStRead call read size= %d mode= %d\n", sectors, mode);
    }
    if (!stm_status) {
        return 0;
    }
    lastError = 0;
    total = 0;
    sceSifWriteBackDCache(buf, sectors * CD_SECTOR_SIZE);
    if (mode) {
        do {
            reply = sceCdStream(0, sectors - total, (u_char *)buf + total * CD_SECTOR_SIZE,
                                CD_STREAM_READ, &dum_mode);
            count = reply & 0xffff;
            status = (u_int)reply >> 16;
            total += count;
            if (status) {
                lastError = status;
                if (CD_debug > 0)
                    printf("sceCdStRead BLK Read cur_size= %d read_size= %d req_size= %d err 0x%x\n",
                           total, count, sectors, status);
            }
        } while (total != sectors && (!status || count));
        if (CD_debug > 0) {
            printf("sceCdStRead BLK Read Ended\n");
        }
        *err = lastError;
    } else {
        reply = sceCdStream(0, sectors, buf, CD_STREAM_READ, &dum_mode);
        total = reply & 0xffff;
        status = (u_int)reply >> 16;
        *err = status;
    }
    return total;
}

/* Disable local reads before asking the IOP to pause. */
int sceCdStPause(void)
{
    stm_status = 0;
    if (CD_debug > 0) {
        printf("sceCdStPause call\n");
    }
    return sceCdStream(0, 0, NULL, CD_STREAM_PAUSE, &dum_mode);
}

/* Enable local reads before asking the IOP to resume. */
int sceCdStResume(void)
{
    stm_status = 1;
    if (CD_debug > 0) {
        printf("sceCdStResume call\n");
    }
    return sceCdStream(0, 0, NULL, CD_STREAM_RESUME, &dum_mode);
}

/* Query the IOP stream state. */
int sceCdStStat(void)
{
    if (CD_debug > 0) {
        printf("sceCdStStat call\n");
    }
    return sceCdStream(0, 0, NULL, CD_STREAM_STAT, &dum_mode);
}

/* Pass a stream control or read request to the normal-command service. */
int sceCdStream(u_int lbn, u_int sectors, void *buf, u_int command, sceCdRMode *mode)
{
    int result;
    if (!ncmd_prechk(CD_CHECK_STREAM)) {
        return 0;
    }
    if (CD_debug > 0) {
        printf("call cdreadstm call\n");
    }
    _rs_data.lbn = lbn;
    _rs_data.sectors = sectors;
    _rs_data.buf = buf;
    _rs_data.command = command;
    if (mode) {
        _rs_data.mode.trycount = mode->trycount;
        _rs_data.mode.spindlctrl = mode->spindlctrl;
        _rs_data.mode.datapattern = mode->datapattern;
    }
    if (CD_debug > 0) {
        printf("call cdreadstm cmd\n");
    }
    sceSifWriteBackDCache(&_rs_data, sizeof(_rs_data));
    if (sceSifCallRpc(&cdrd, CD_STREAM, 0, &_rs_data, sizeof(_rs_data),
                      ncmdrdata, 4, NULL, NULL) < 0) {
        SignalSema(ncmd_semid);
        return 0;
    }
    if (CD_debug > 0) {
        printf("cdread end\n");
    }
    result = N_REPLY(0);
    SignalSema(ncmd_semid);
    return result;
}
