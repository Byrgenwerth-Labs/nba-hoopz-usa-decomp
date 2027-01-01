#include "libgraph.h"
#include "libdev.h"
#include "libdma.h"

#define GIF_CTRL EE_IO(u_int, 0x10003000)
#define GIF_RESET 1
#define VIF_STCYCL_4_4 0x01000404
#define VIF_STMASK 0x20000000
#define VIF_STMOD 0x05000000
#define VIF_ITOP_CODE 0x04000000
#define VIF_UNMASK_PATH3 0x06000000
#define VIF_MASK_ME0 2
#define VU1_RESET 0x200
#define VIF_BASE_CODE 0x03000000
#define VIF_OFFSET_CODE 0x02000000

/* Reset VIF1 and GIF. The VU1 reset bit lives in COP2 FBRST (vi28),
 * which requires explicit EE coprocessor transfers and sync instructions. */
void sceGsResetPath(void)
{
    static u_int init_vif_regs[8] __attribute__((aligned(16))) = {
        VIF_STCYCL_4_4, VIF_STMASK, 0, VIF_STMOD,
        VIF_UNMASK_PATH3, VIF_BASE_CODE, VIF_OFFSET_CODE, VIF_ITOP_CODE
    };
    u_long128 *commands;
    VIF_FBRST(VIF1_BASE) = VIF_RESET;
    VIF_ERR(VIF1_BASE) = VIF_MASK_ME0;
    __asm__("sync\n\t"
            "cfc2 $4,$28\n\t"
            "ori $4,$4,%0\n\t"
            "ctc2 $4,$28\n\t"
            "sync.p"
            : : "i"(VU1_RESET) : "$4", "memory");
    commands = (u_long128 *)init_vif_regs;
    VIF1_FIFO_IO = commands[0];
    VIF1_FIFO_IO = commands[1];
    GIF_CTRL = GIF_RESET;
}
