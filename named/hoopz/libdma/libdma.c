#include "eeio.h"

/* Return the old stall address. All ones queries it without writing. */
u_int sceDmaPutStallAddr(u_int addr)
{
    u_int old = *(const volatile u_int *)D_STADR;

    if (addr != ~0U) {
        *(volatile u_int *)D_STADR = addr;
    }
    return old;
}
