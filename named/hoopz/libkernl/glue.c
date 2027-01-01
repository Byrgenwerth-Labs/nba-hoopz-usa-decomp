#include "kernel.h"
#include "stat.h"

#define INTC_STAT (*(u_int *)0x1000f000)
#define INTC_VBLANK_S 4

/* Acknowledge pending VBlank, wait for a new one, then clear the request. */
void VSync(void)
{
    writeEEReg(&INTC_STAT, INTC_VBLANK_S);
    do {
    } while (!(readEEReg(&INTC_STAT) & INTC_VBLANK_S));
    INTC_STAT = INTC_VBLANK_S;
}

/* Poll INTC or accept a kernel notification and return the saved counter. */
long VSync2(void)
{
    int flag;
    long count;
    SetVSyncFlag(&flag, &count);
    flag = 0;
    writeEEReg(&INTC_STAT, INTC_VBLANK_S);
    do {
    } while (!(readEEReg(&INTC_STAT) & INTC_VBLANK_S) && !flag);
    INTC_STAT = INTC_VBLANK_S;
    return count;
}

/* Advance the heap pointer with interrupts masked and return its previous value. */
char *sbrk(int nbytes)
{
    static char *heap_ptr = _end;
    char *base, *ptr;
    u_int oldstat;

    oldstat = interrupt_state();

    if (oldstat) {
        disable_interrupts();
    }
    ptr = heap_ptr + nbytes;
    if (ptr > EndOfHeap()) {
        errno = ENOMEM;
        if (oldstat) {
            enable_interrupts();
        }
        return (char *)-1;
    }
    base = heap_ptr;
    heap_ptr = ptr;
    if (oldstat) {
        enable_interrupts();
    }
    return base;
}
