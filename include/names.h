// names.h -- names of ours for numbers that the source uses in more than one file. The debug info has names for the values of its enums (types.h) only

#ifndef HH_NAMES_H
#define HH_NAMES_H

// The bigger and the smaller of two numbers. The EE has an instruction for each of floats; which of its two operands comes first shows the order here (get_shot_base)
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) > (b) ? (b) : (a))

// Two places in the buffer of SetJumpPS2(). sleep() and create_process() show them: the stack pointer, and where LongJumpPS2() goes on
#define JB_SP 9
#define JB_RA 10

// The four bytes that a command of a script reads at offset n behind the place where it stands, the lowest first. pani is the command's anidata
#define SCRIPT_WORD(n) ((*(char *) (((int) pani->pscript & 0x7FFFFFF) + (n)) & 0xFF) \
        | ((*(char *) (((int) pani->pscript & 0x7FFFFFF) + ((n) + 1)) << 8) & 0xFF00) \
        | ((*(char *) (((int) pani->pscript & 0x7FFFFFF) + ((n) + 2)) << 16) & 0xFF0000) \
        | (*(char *) (((int) pani->pscript & 0x7FFFFFF) + ((n) + 3)) << 24))

// The bits of PSPadData, a 1 for what is pressed: PadRead() in pad.c makes them of those that Sony's library returns
#define PAD_START 0x0008
#define PAD_UP 0x0010
#define PAD_RIGHT 0x0020
#define PAD_DOWN 0x0040
#define PAD_LEFT 0x0080
#define PAD_L2 0x0100
#define PAD_R2 0x0200
#define PAD_R1 0x0400
#define PAD_L1 0x0800
#define PAD_CROSS 0x1000
#define PAD_CIRCLE 0x2000
#define PAD_TRIANGLE 0x4000
#define PAD_SQUARE 0x8000

#endif
