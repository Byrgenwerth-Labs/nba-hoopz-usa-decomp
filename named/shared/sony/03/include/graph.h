/* Header name ours. Public types from the game types.h. */
#ifndef GRAPH_H
#define GRAPH_H
#include "ee.h"
typedef struct {
    unsigned int EN1 : 1;
    unsigned int EN2 : 1;
    unsigned int CRTMD : 3;
    unsigned int MMOD : 1;
    unsigned int AMOD : 1;
    unsigned int SLBG : 1;
    unsigned int ALP : 8;
    unsigned int p0 : 16;
    unsigned int p1;
} tGS_PMODE;
typedef struct {
    unsigned int INT : 1;
    unsigned int FFMD : 1;
    unsigned int DPMS : 2;
    unsigned int p0 : 28;
    unsigned int p1;
} tGS_SMODE2;
typedef struct {
    unsigned int FBP : 9;
    unsigned int FBW : 6;
    unsigned int PSM : 5;
    unsigned int p0 : 12;
    unsigned int DBX : 11;
    unsigned int DBY : 11;
    unsigned int p1 : 10;
} tGS_DISPFB2;
typedef struct {
    unsigned int DX : 12;
    unsigned int DY : 11;
    unsigned int MAGH : 4;
    unsigned int MAGV : 2;
    unsigned int p0 : 3;
    unsigned int DW : 12;
    unsigned int DH : 11;
    unsigned int p1 : 9;
} tGS_DISPLAY2;
typedef struct {
    unsigned int R : 8;
    unsigned int G : 8;
    unsigned int B : 8;
    unsigned int p0 : 8;
    unsigned int p1;
} tGS_BGCOLOR;
typedef struct {
    unsigned long NLOOP : 15;
    unsigned long EOP : 1;
    unsigned long pad16 : 16;
    unsigned long id : 14;
    unsigned long PRE : 1;
    unsigned long PRIM : 11;
    unsigned long FLG : 2;
    unsigned long NREG : 4;
    unsigned long REGS0 : 4;
    unsigned long REGS1 : 4;
    unsigned long REGS2 : 4;
    unsigned long REGS3 : 4;
    unsigned long REGS4 : 4;
    unsigned long REGS5 : 4;
    unsigned long REGS6 : 4;
    unsigned long REGS7 : 4;
    unsigned long REGS8 : 4;
    unsigned long REGS9 : 4;
    unsigned long REGS10 : 4;
    unsigned long REGS11 : 4;
    unsigned long REGS12 : 4;
    unsigned long REGS13 : 4;
    unsigned long REGS14 : 4;
    unsigned long REGS15 : 4;
} __attribute__((aligned(16))) sceGifTag;
typedef struct {
    unsigned long SBP : 14;
    unsigned long pad14 : 2;
    unsigned long SBW : 6;
    unsigned long pad22 : 2;
    unsigned long SPSM : 6;
    unsigned long pad30 : 2;
    unsigned long DBP : 14;
    unsigned long pad46 : 2;
    unsigned long DBW : 6;
    unsigned long pad54 : 2;
    unsigned long DPSM : 6;
    unsigned long pad62 : 2;
} sceGsBitbltbuf;
typedef struct {
    unsigned long pad00;
} sceGsFinish;
typedef struct {
    unsigned long XDR : 2;
    unsigned long pad02 : 62;
} sceGsTrxdir;
typedef struct {
    unsigned long SSAX : 11;
    unsigned long pad11 : 5;
    unsigned long SSAY : 11;
    unsigned long pad27 : 5;
    unsigned long DSAX : 11;
    unsigned long pad43 : 5;
    unsigned long DSAY : 11;
    unsigned long DIR : 2;
    unsigned long pad61 : 3;
} sceGsTrxpos;
typedef struct {
    unsigned long RRW : 12;
    unsigned long pad12 : 20;
    unsigned long RRH : 12;
    unsigned long pad44 : 20;
} sceGsTrxreg;
typedef struct {
    tGS_PMODE pmode;
    tGS_SMODE2 smode2;
    tGS_DISPFB2 dispfb;
    tGS_DISPLAY2 display;
    tGS_BGCOLOR bgcolor;
} sceGsDispEnv;
typedef struct {
    sceGifTag giftag0;
    sceGsBitbltbuf bitbltbuf;
    long bitbltbufaddr;
    sceGsTrxpos trxpos;
    long trxposaddr;
    sceGsTrxreg trxreg;
    long trxregaddr;
    sceGsTrxdir trxdir;
    long trxdiraddr;
    sceGifTag giftag1;
} sceGsLoadImage;
typedef struct {
    u_int vifcode[4];
    sceGifTag giftag;
    sceGsBitbltbuf bitbltbuf;
    long bitbltbufaddr;
    sceGsTrxpos trxpos;
    long trxposaddr;
    sceGsTrxreg trxreg;
    long trxregaddr;
    sceGsFinish finish;
    long finishaddr;
    sceGsTrxdir trxdir;
    long trxdiraddr;
} sceGsStoreImage;
typedef struct {
    short sceGsInterMode;
    short sceGsOutMode;
    short sceGsFFMode;
    short sceGsVersion;
    int (*sceGsVSCfunc)();
    int sceGsVSCid;
} sceGsGParam;

/* Graphics register names and constants used in the transfer paths. */
#include "hw.h"
enum { GS_NTSC = 2, GS_PAL = 3, GS_480P = 0x50, GS_INTERLACE = 1,
       GS_PSMCT32 = 0, GS_PSMCT24 = 1, GS_PSMCT16 = 2, GS_PSMCT16S = 10,
       GS_PSMT8 = 19, GS_PSMT4 = 20, GS_PSMT8H = 27, GS_PSMT4HL = 36, GS_PSMT4HH = 44,
       GS_PSMZ32 = 48, GS_PSMZ24 = 49, GS_PSMZ16 = 50, GS_PSMZ16S = 58 };
#define D1_CHCR ((u_int *)0x10009000)
#define D1_MADR ((u_int *)0x10009010)
#define D1_QWC ((u_int *)0x10009020)
#define D2_CHCR ((u_int *)0x1000a000)
#define D2_MADR ((u_int *)0x1000a010)
#define D2_QWC ((u_int *)0x1000a020)
#define GIF_CTRL ((u_int *)0x10003000)
#define VIF1_STAT ((u_int *)0x10003c00)
#define VIF1_FBRST ((u_int *)0x10003c10)
#define VIF1_FIFO ((u_long128 *)0x10005000)
#define VIF_MSKPATH3 0x06000000
#define VIF1_REVERSE 0x800000
#define VIF1_FQC 0x1f000000
#define GS_CSR ((u_long *)0x12001000)
#define GS_BUSDIR ((u_long *)0x12001040)
#define GS_FINISH 2
#define GS_FINISH_MASK 0x200
#define GS_FLUSH 0x100
#define DMA_TIMEOUT 0x1000000U
#define DMA_SEND (DMA_STR | 1)
#define SCRATCHPAD 0x70000000
#define DMA_SPR 0x80000000
/* Program a DMA address register, preserving the scratchpad selection bit. */
static __inline__ void setMadr(u_int *port, const void *p)
{
    u_int addr = (u_int)p;
    if ((addr & SCRATCHPAD) == SCRATCHPAD)
        WRITE_HW(port, (addr & DMA_PHYSICAL) | DMA_SPR);
    else
        WRITE_HW(port, addr & DMA_PHYSICAL);
}

sceGsGParam *sceGsGetGParam(void);
int GsGetIMR(void);
int GsPutIMR(int);
int sceOpen(const char *, int);
int sceRead(int, void *, int);
int sceClose(int);
int atoi(const char *);
#endif
