/* EE interrupt-context SuspendThread entry point, in assembly. */
__asm__(".text\n"
        ".set noreorder\n"
        ".globl iSuspendThread\n"
        ".ent iSuspendThread\n"
        "iSuspendThread:\n"
        "    addiu $3,$0,-56\n"
        "    syscall\n"
        "    jr $31\n"
        "    nop\n"
        ".end iSuspendThread\n"
        ".set reorder\n");
