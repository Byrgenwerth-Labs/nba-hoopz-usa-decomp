#include "ee.h"

/* Public layouts from the game headers. */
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
    tGS_PMODE pmode;
    tGS_SMODE2 smode2;
    tGS_DISPFB2 dispfb;
    tGS_DISPLAY2 display;
    tGS_BGCOLOR bgcolor;
} sceGsDispEnv;
typedef struct {
    short sceGsInterMode;
    short sceGsOutMode;
    short sceGsFFMode;
    short sceGsVersion;
    int (*sceGsVSCfunc)();
    int sceGsVSCid;
} sceGsGParam;
extern sceGsGParam *sceGsGetGParam(void);
