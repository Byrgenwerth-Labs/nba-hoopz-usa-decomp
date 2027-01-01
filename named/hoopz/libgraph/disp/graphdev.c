#include "libgraph.h"

/* Our names for the display modes, register bits and timing offsets. */
#define GS_NTSC 2
#define GS_PAL 3
#define GS_INTERLACE 1
#define GS_PMODE_RC2 0x66
#define GS_DOTS 2560
#define GS_SMODE2_INT 1
#define GS_SMODE2_FFMD 2
#define NTSC_X 636UL
#define NTSC_Y 25
#define PAL_X 656UL
#define PAL_Y 36
#define DISPLAY(dx,dy,mag,w,h) \
    (((u_long)(dx) & 0xfff) | (((u_long)(dy) & 0xfff) << 12) | \
     ((u_long)((mag)-1) << 23) | ((u_long)((w)-1) << 32) | ((u_long)((h)-1) << 44))

/* Set the GS read circuit, framebuffer pitch and NTSC/PAL display window. */
void sceGsSetDefDispEnv(sceGsDispEnv *env, short psm, short width, short height,
                        short dx, short dy)
{
    sceGsGParam *gp = sceGsGetGParam();
    int mag;
    *(u_long *)&env->pmode = GS_PMODE_RC2;
    if (gp->sceGsInterMode) {
        if (gp->sceGsFFMode)
            *(u_long *)&env->smode2 = GS_SMODE2_INT | GS_SMODE2_FFMD;
        else
            *(u_long *)&env->smode2 = GS_SMODE2_INT;
    } else {
        *(u_long *)&env->smode2 = GS_SMODE2_FFMD;
    }
    *(u_long *)&env->dispfb = ((u_long)(psm & 15) << 15) |
                              ((u_long)(((width + 63) >> 6) & 63) << 9);
    if (gp->sceGsOutMode == GS_NTSC) {
        if (gp->sceGsInterMode == GS_INTERLACE) {
            mag = (GS_DOTS + width - 1) / width;
            *(u_long *)&env->display =
                DISPLAY(NTSC_X + dx * mag, 2 * NTSC_Y + dy, mag, mag * width,
                        gp->sceGsFFMode ? height * 2 : height);
        } else {
            mag = (GS_DOTS + width - 1) / width;
            *(u_long *)&env->display =
                DISPLAY(NTSC_X + dx * mag, NTSC_Y + dy, mag, mag * width, height);
        }
    } else if (gp->sceGsOutMode == GS_PAL) {
        if (gp->sceGsInterMode == GS_INTERLACE) {
            mag = (GS_DOTS + width - 1) / width;
            *(u_long *)&env->display =
                DISPLAY(PAL_X + dx * mag, 2 * PAL_Y + dy, mag, mag * width,
                        gp->sceGsFFMode ? height * 2 : height);
        } else {
            mag = (GS_DOTS + width - 1) / width;
            *(u_long *)&env->display =
                DISPLAY(PAL_X + dx * mag, PAL_Y + dy, mag, mag * width, height);
        }
    } else {
        printf("sceGsDefDispEnv:Not support displaymode for %d!!\n", gp->sceGsOutMode);
    }
    *(u_long *)&env->bgcolor = 0;
}
