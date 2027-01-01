// graphdev.c -- GS display registers
#include "graph.h"

/* Store all 64 bits of each display register. */
static __inline__ void writeDisplay(u_int address, u_long value)
{
    *(volatile u_long *)address = value;
}

/* Program the display registers selected by the GS version. */
void sceGsPutDispEnv(sceGsDispEnv *disp)
{
    if (sceGsGetGParam()->sceGsVersion == GS_VERSION_1) {
        writeDisplay(GS_PMODE, *(u_long *)&disp->pmode);
        writeDisplay(GS_DISPFB1, *(u_long *)&disp->dispfb);
        writeDisplay(GS_DISPLAY1, *(u_long *)&disp->display);
        writeDisplay(GS_EARLY_BGCOLOR, *(u_long *)&disp->bgcolor);
    } else {
        writeDisplay(GS_PMODE, *(u_long *)&disp->pmode);
        writeDisplay(GS_SMODE2, *(u_long *)&disp->smode2);
        writeDisplay(GS_DISPFB2, *(u_long *)&disp->dispfb);
        writeDisplay(GS_DISPLAY2, *(u_long *)&disp->display);
        writeDisplay(GS_BGCOLOR, *(u_long *)&disp->bgcolor);
    }
}
