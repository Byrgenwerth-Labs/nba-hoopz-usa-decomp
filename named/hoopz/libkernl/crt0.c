/* crt0.s, wrapped in C for the EE compiler. */

/* Clear BSS, set up the main thread and heap, and run main. Assembly. */
__asm__(
    ".text\n"
    ".set noreorder\n"
    ".globl _start\n"
    ".ent _start\n"
    ".align 4\n"
    "ENTRYPOINT:\n"
    "zerobss:\n"
    "_start:\n"
    "    lui $2,%hi(_fbss)\n"
    "    lui $3,%hi(_end)\n"
    "    addiu $2,$2,%lo(_fbss)\n"
    "    addiu $3,$3,%lo(_end)\n"
    "1:\n"
    "    nop\n"
    "    nop\n"
    "    sq $0,0($2)\n"
    "    bltu $2,$3,clear_bss\n"
    "    addiu $2,$2,16\n"
    /* The loop starts on the pair of nops before the store. */
    ".equ clear_bss,1b\n"
    /* SetupThread(gp, stack, stack_size, args, root) */
    "    lui $4,%hi(_gp)\n"
    "    lui $5,%hi(_stack)\n"
    "    lui $6,%hi(_stack_size)\n"
    "    lui $7,%hi(_args)\n"
    "    lui $8,%hi(_root)\n"
    "    addiu $4,$4,%lo(_gp)\n"
    "    addiu $5,$5,%lo(_stack)\n"
    "    addiu $6,$6,%lo(_stack_size)\n"
    "    addiu $7,$7,%lo(_args)\n"
    "    addiu $8,$8,%lo(_root)\n"
    "    daddu $28,$4,$0\n"
    "    addiu $3,$0,60\n"
    "    syscall\n"
    "    daddu $29,$2,$0\n"
    /* SetupHeap(end, heap_size) */
    "    lui $4,%hi(_end)\n"
    "    lui $5,%hi(_heap_size)\n"
    "    addiu $4,$4,%lo(_end)\n"
    "    addiu $5,$5,%lo(_heap_size)\n"
    "    addiu $3,$0,61\n"
    "    syscall\n"
    "    jal FlushCache\n"
    "    daddu $4,$0,$0\n"
    "    ei\n"
    "    lui $2,%hi(_args)\n"
    "    addiu $2,$2,%lo(_args)\n"
    "    lw $4,0($2)\n"
    "    jal main\n"
    "    addiu $5,$2,4\n"
    "    j Exit\n"
    "    daddu $4,$2,$0\n"
    ".end _start\n"
    ".set reorder\n"
);

/* Exit with status zero. Assembly. */
__asm__(
    ".text\n"
    ".set noreorder\n"
    ".globl _exit\n"
    ".ent _exit\n"
    "_exit:\n"
    "    j Exit\n"
    "    daddu $4,$0,$0\n"
    ".end _exit\n"
    ".set reorder\n"
);

/* Terminate a thread returning through its root handler. Assembly. */
__asm__(
    ".text\n"
    ".set noreorder\n"
    ".ent _root\n"
    "_root:\n"
    "    addiu $3,$0,35\n"     /* ExitThread */
    "    syscall\n"
    ".end _root\n"
    ".set reorder\n"
);

/* Pass -1 as the heap size and reserve space for the startup arguments. */
__asm__(".equ _heap_size,-1\n"
        ".lcomm _args,384\n");
