#include "libgraph.h"
#include "libdev.h"
#include "libdma.h"

int printf(const char *format, ...);

#define D1_CHCR EE_IO(u_int, 0x10009000)
#define D1_MADR EE_IO(u_int, 0x10009010)
#define D1_QWC EE_IO(u_int, 0x10009020)
#define D1_TADR EE_IO(u_int, 0x10009030)
#define D2_CHCR EE_IO(u_int, 0x1000a000)
#define D2_MADR EE_IO(u_int, 0x1000a010)
#define D2_QWC EE_IO(u_int, 0x1000a020)
#define D2_TADR EE_IO(u_int, 0x1000a030)
#define GIF_STAT EE_IO(u_int, 0x10003020)
#define GIF_PATH 0xc00
#define VU1_RUN 0x100
#define PATH_TIMEOUT 0x1000000
#define BUSY_DMA1 1
#define BUSY_DMA2 2
#define BUSY_VIF1 4
#define BUSY_VU1 8
#define BUSY_GIF 16

/* Poll VU1 through the COP2 VPU-STAT special register. */
static inline u_int vuStatus(void)
{
    u_int status;
    __asm__ volatile ("cfc2 %0,$29" : "=r"(status));
    return status;
}

/* Dump both DMA channels and the downstream stages on timeout. */
static inline int reportTimeout(const char *message)
{
    printf(message);
    printf("\t<D1_CHCR=%08x:", D1_CHCR);
    printf("D1_TADR=%08x:", D1_TADR);
    printf("D1_MADR=%08x:", D1_MADR);
    printf("D1_QWC=%08x>\r\n", D1_QWC);
    printf("\t<D2_CHCR=%08x:", D2_CHCR);
    printf("D2_TADR=%08x:", D2_TADR);
    printf("D2_MADR=%08x:", D2_MADR);
    printf("D2_QWC=%08x>\r\n", D2_QWC);
    printf("\t<VIF1_STAT=%08x:", VIF_STAT(VIF1_BASE));
    printf("GIF_STAT=%08x>\r\n", GIF_STAT);
    return -1;
}

/* Wait for each stage, or report a bit for each busy stage in poll mode.
 * VU1 status reads use the COP2 instruction above. */
int sceGsSyncPath(int mode, u_short timeout)
{
    u_int count = 0;
    int busy = 0;
    u_int status;

    if (!mode) {
        while (D1_CHCR & DMA_START) {
            if (count++ > PATH_TIMEOUT) {
                return reportTimeout("sceGsSyncPath: DMA Ch.1 does not terminate\r\n");
            }
        }
        while (D2_CHCR & DMA_START) {
            if (count++ > PATH_TIMEOUT) {
                return reportTimeout("sceGsSyncPath: DMA Ch.2 does not terminate\r\n");
            }
        }
        while (VIF_STAT(VIF1_BASE) & (VIF1_FQC | VIF_VPS)) {
            if (count++ > PATH_TIMEOUT) {
                return reportTimeout("sceGsSyncPath: VIF1 does not terminate\r\n");
            }
        }
        status = vuStatus();
        while (status & VU1_RUN) {
            if (count++ > PATH_TIMEOUT) {
                return reportTimeout("sceGsSyncPath: VU1 does not terminate\r\n");
            }
            status = vuStatus();
        }
        while (GIF_STAT & GIF_PATH) {
            if (count++ > PATH_TIMEOUT) {
                return reportTimeout("sceGsSyncPath: GIF does not terminate\r\n");
            }
        }
        return 0;
    }
    if (D1_CHCR & DMA_START) busy |= BUSY_DMA1;
    if (D2_CHCR & DMA_START) busy |= BUSY_DMA2;
    if (VIF_STAT(VIF1_BASE) & (VIF1_FQC | VIF_VPS)) busy |= BUSY_VIF1;
    status = vuStatus();
    if (status & VU1_RUN) busy |= BUSY_VU1;
    if (GIF_STAT & GIF_PATH) busy |= BUSY_GIF;
    return busy;
}
