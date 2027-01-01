#include "libgraph.h"
#include "ee_regs.h"

#define GS_CSR EE_IO(u_long, 0x12001000)
#define GS_CSR_RESET 0x200
#define GS_CSR_FLUSH 0x100
#define GS_IMR_MASK 0xff00
#define GS_VBLANK_START 2
#define GS_RESET 0
#define GS_FLUSH 1

/* Reset the GS and CRT or flush the drawing queue. */
void sceGsResetGraph(short mode, short inter, short omode, short ffmode)
{
    sceGsGParam *gp;
    switch (mode) {
    case GS_RESET:
        gp = sceGsGetGParam();
        GS_CSR = GS_CSR_RESET;
        gp->sceGsInterMode = inter;
        gp->sceGsOutMode = omode;
        gp->sceGsVersion = (GS_CSR >> 16) & 0xff;
        GsPutIMR(GS_IMR_MASK);
        gp->sceGsFFMode = ffmode ? 1 : 0;
        if (gp->sceGsVSCfunc) {
            DisableIntc(GS_VBLANK_START);
            RemoveIntcHandler(GS_VBLANK_START, gp->sceGsVSCid);
            gp->sceGsVSCfunc = 0;
            gp->sceGsVSCid = 0;
        }
        SetGsCrt(inter & 1, omode & 0xff, ffmode & 1);
        break;
    case GS_FLUSH:
        GS_CSR = GS_CSR_FLUSH;
        break;
    }
}
