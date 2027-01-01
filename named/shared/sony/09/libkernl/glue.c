#include "glue.h"

#define ENOMEM 12
#define MEMORY_SIZE (2 * 1024 * 1024)

/* Acknowledge pending VBlank, wait for a new one, then clear the request. */
void VSync(void)
{
    INTC_STAT = INTC_VBLANK_S;
    do {
    } while (!(INTC_STAT & INTC_VBLANK_S));
    INTC_STAT = INTC_VBLANK_S;
}

/* Poll INTC or accept a kernel notification and return the saved counter. */
u_long VSync2(void)
{
    int flag;
    u_long count;
    SetVSyncFlag(&flag, &count);
    flag = 0;
    INTC_STAT = INTC_VBLANK_S;
    do {
    } while (!(INTC_STAT & INTC_VBLANK_S) && !flag);
    INTC_STAT = INTC_VBLANK_S;
    return count;
}

/* Move the heap limit with COP0 interrupts disabled and return its previous value. */
void *sbrk(int increment)
{
    static char *heap_ptr = _end;
    char *next, *old;
    u_int status = interrupt_state();
    if (status)
        disable_interrupts();
    next = heap_ptr + increment;
    if (next > EndOfHeap()) {
        *__errno() = ENOMEM;
        EI();
        return (void *)-1;
    }
    old = heap_ptr;
    heap_ptr = next;
    if (status)
        EI();
    return old;
}

/* Print all eight hexadecimal digits of a word. */
void putnum(u_int value)
{
    char buf[9], *p = buf;
    int i;
    int digit;
    for (i = 7; i >= 0; i--) {
        digit = (value >> (i * 4)) & 15;
        if (digit < 10)
            digit += '0';
        else
            digit += 'a' - 10;
        *p++ = digit;
    }
    *p = 0;
    print(buf);
}

/* Supply the monitor's fixed memory and cache sizes. */
void get_mem_info(struct meminfo *info)
{
    info->size = MEMORY_SIZE;
    info->icsize = 0;
    info->dcsize = 0;
}
