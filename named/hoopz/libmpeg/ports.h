// ports.h -- EE word transfers to the IPU and DMA controller
#ifndef HOOPZ_PORTS_H
#define HOOPZ_PORTS_H

/* Poll the port again even when its address stays the same. */
static __inline__ u_int readEEReg(const u_int *addr)
{
    return *(volatile const u_int *)addr;
}

/* Issue a word store to the selected device. */
static __inline__ void writeEEReg(u_int *addr, u_int value)
{
    *(volatile u_int *)addr = value;
}

/* EE COP0 assembly. Retry DI until the interrupt enable bit clears. */
static __inline__ void maskInterrupts(void)
{
    u_int mask;

    __asm__("lui %0,%1" : "=r"(mask) : "i"(STATUS_EIE >> 16));
    __asm__(".set push\n\t.set noreorder\n\t.p2align 3\n"
            "1: di\n\tsync.p\n\tmfc0 $2,$12\n\tand $2,$2,%0\n\t"
            "nop\n\tbnez $2,1b\n\tnop\n\t.set pop" : : "r"(mask) : "$2", "memory");
}

/* Wait for the busy bit to clear before issuing another command. */
static __inline__ void waitIpuReady(void)
{
    do {
    } while ((int)readEEReg(&IPU_CTRL) < 0);
}

#endif
