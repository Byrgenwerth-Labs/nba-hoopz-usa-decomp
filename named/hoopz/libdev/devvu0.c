/* VU0 control through COP2. Save and restore the VU0 control state. */
#include "devvu.h"

static int sceDevVu0Sync(void);

enum { FORCE_BREAK = 1 << VU0_SHIFT, RESET = 2 << VU0_SHIFT,
       D_BIT = VU0_SHIFT + 2, T_BIT = VU0_SHIFT + 3,
       D_ENABLE = 1 << D_BIT, T_ENABLE = 1 << T_BIT,
       STAT_BREAK = 2 << VU0_SHIFT, STAT_DSTOP = 4 << VU0_SHIFT,
       STAT_TSTOP = 8 << VU0_SHIFT };

/* COP2 assembly reads the VU0 status nibble. Only running without a stop bit is busy. */
static int sceDevVu0CheckBusy(void)
{
    u_int stat;
    __asm__(VU_BEGIN "cfc2 %0,$vi29\n\tandi %0,%0,15" VU_END : "=r"(stat));
    return stat == VU0_RUNNING_BIT;
}

/* Assert reset through the COP2 control register FBRST. */
void sceDevVu0Reset(void)
{
    REQUEST_FBRST(RESET);
}

/* Pause through COP2 FBRST. Treat idle and T-stop as success. */
int sceDevVu0Pause(void)
{
    int paused = 0;
    switch (sceDevVu0Sync()) {
    case VU_RUNNING:
        REQUEST_FBRST(FORCE_BREAK);
    case VU_IDLE:
    case VU_TSTOP:
        paused = 1;
        break;
    case VU_BREAK:
    case VU_DSTOP:
        break;
    }
    return paused;
}

/* Restart a stopped program at its saved microprogram counter. */
int sceDevVu0Continue(void)
{
    int resumed = 0;
    switch (sceDevVu0Sync()) {
    case VU_BREAK:
    case VU_DSTOP:
    case VU_TSTOP:
        sceDevVu0Exec(sceDevVu0GetTpc());
        resumed = 1;
        break;
    }
    return resumed;
}

/* Set the D-bit enable in COP2 FBRST. */
void sceDevVu0PutDBit(int enable)
{
    u_int control;
    READ_VI(28, control);
    if (enable == 1)
        control |= D_ENABLE;
    else
        control &= ~D_ENABLE;
    WRITE_VI(28, control);
}

/* Set the T-bit enable in COP2 FBRST. */
void sceDevVu0PutTBit(int enable)
{
    u_int control;
    READ_VI(28, control);
    if (enable == 1)
        control |= T_ENABLE;
    else
        control &= ~T_ENABLE;
    WRITE_VI(28, control);
}

/* Read the D-bit enable from COP2 FBRST. */
int sceDevVu0GetDBit(void)
{
    u_int control;
    READ_FBRST_BIT(D_BIT, control);
    return control & 1;
}

/* Read the T-bit enable from COP2 FBRST. */
int sceDevVu0GetTBit(void)
{
    u_int control;
    READ_FBRST_BIT(T_BIT, control);
    return control & 1;
}

/* Read COP2 VPU-STAT and give forced break priority. */
static int sceDevVu0Sync(void)
{
    u_int stat, brk;
    READ_VPU_BREAK(STAT_BREAK, stat, brk);
    if (brk)
        return VU_BREAK;
    if (stat & STAT_DSTOP)
        return VU_DSTOP;
    if (stat & STAT_TSTOP)
        return VU_TSTOP;
    return (stat & VU0_RUNNING_BIT) ? VU_RUNNING : VU_IDLE;
}

/* Start VU0 using CMSAR0 and the VCALLMSR instruction. */
void sceDevVu0Exec(u_short address)
{
    WRITE_VI(27, address);
    __asm__("vcallmsr $vi27");
}

/* Read TPC from VI26. */
u_short sceDevVu0GetTpc(void)
{
    u_int tpc;
    READ_VI(26, tpc);
    return tpc;
}

/* The scalar transfers use $2 as scratch between COP2 and memory. */
/* VU0 register assembly. Save the flags, R/I/Q and VI bank to the condition buffer.
 * The VF area occupies the first 512 bytes. Leave it alone in this entry. */
__asm__(
    ".text\n.set noreorder\n"
    ".globl sceDevVu0GetCnd\n.ent sceDevVu0GetCnd\n"
    "sceDevVu0GetCnd:\n"
    "    addiu $sp,$sp,-32\n"
    "    sd    $16,0($sp)\n"
    "    sd    $31,16($sp)\n"
    "    jal   sceDevVu0CheckBusy\n"
    "     move $16,$4\n"
    "    bnez  $2,1f\n"
    "     move $2,$0\n"
    /* STATUS, MAC, CLIP, R, I, Q and the sixteen integer registers. */
    "    cfc2  $3,$vi16\n    li    $2,1\n    sw    $3,512($16)\n"
    "    cfc2  $3,$vi17\n    sw    $3,516($16)\n"
    "    cfc2  $3,$vi18\n    sw    $3,520($16)\n"
    "    cfc2  $3,$vi20\n    sw    $3,524($16)\n"
    "    cfc2  $3,$vi21\n    sw    $3,528($16)\n"
    "    cfc2  $3,$vi22\n    sw    $3,532($16)\n"
    "    cfc2  $3,$vi0\n    sh    $3,536($16)\n"
    "    cfc2  $3,$vi1\n    sh    $3,538($16)\n"
    "    cfc2  $3,$vi2\n    sh    $3,540($16)\n"
    "    cfc2  $3,$vi3\n    sh    $3,542($16)\n"
    "    cfc2  $3,$vi4\n    sh    $3,544($16)\n"
    "    cfc2  $3,$vi5\n    sh    $3,546($16)\n"
    "    cfc2  $3,$vi6\n    sh    $3,548($16)\n"
    "    cfc2  $3,$vi7\n    sh    $3,550($16)\n"
    "    cfc2  $3,$vi8\n    sh    $3,552($16)\n"
    "    cfc2  $3,$vi9\n    sh    $3,554($16)\n"
    "    cfc2  $3,$vi10\n    sh    $3,556($16)\n"
    "    cfc2  $3,$vi11\n    sh    $3,558($16)\n"
    "    cfc2  $3,$vi12\n    sh    $3,560($16)\n"
    "    cfc2  $3,$vi13\n    sh    $3,562($16)\n"
    "    cfc2  $3,$vi14\n    sh    $3,564($16)\n"
    "    cfc2  $3,$vi15\n    sh    $3,566($16)\n"
    "1:  ld    $31,16($sp)\n"
    "    ld    $16,0($sp)\n"
    "    jr    $31\n"
    "     addiu $sp,$sp,32\n"
    ".end sceDevVu0GetCnd\n.set reorder\n"
);

/* VU0 register assembly. This version stores VF with SQC2 even on PutCnd,
 * then restores control and integer registers from the rest of the block. */
__asm__(
    ".text\n.set noreorder\n"
    ".globl sceDevVu0PutCnd\n.ent sceDevVu0PutCnd\n"
    "sceDevVu0PutCnd:\n"
    "    addiu $sp,$sp,-48\n"
    "    sd    $17,16($sp)\n"
    "    sd    $16,0($sp)\n"
    "    move  $17,$4\n"
    "    sd    $31,32($sp)\n"
    "    jal   sceDevVu0CheckBusy\n"
    "     move $16,$17\n"
    "    bnez  $2,1f\n"
    "     move $2,$0\n"
    /* One quadword per VF. */
    "    sqc2  $vf0,0($16)\n"
    "    sqc2  $vf1,16($16)\n"
    "    sqc2  $vf2,32($16)\n"
    "    sqc2  $vf3,48($16)\n"
    "    sqc2  $vf4,64($16)\n"
    "    sqc2  $vf5,80($16)\n"
    "    sqc2  $vf6,96($16)\n"
    "    sqc2  $vf7,112($16)\n"
    "    sqc2  $vf8,128($16)\n"
    "    sqc2  $vf9,144($16)\n"
    "    sqc2  $vf10,160($16)\n"
    "    sqc2  $vf11,176($16)\n"
    "    sqc2  $vf12,192($16)\n"
    "    sqc2  $vf13,208($16)\n"
    "    sqc2  $vf14,224($16)\n"
    "    sqc2  $vf15,240($16)\n"
    "    sqc2  $vf16,256($16)\n"
    "    sqc2  $vf17,272($16)\n"
    "    sqc2  $vf18,288($16)\n"
    "    sqc2  $vf19,304($16)\n"
    "    sqc2  $vf20,320($16)\n"
    "    sqc2  $vf21,336($16)\n"
    "    sqc2  $vf22,352($16)\n"
    "    sqc2  $vf23,368($16)\n"
    "    sqc2  $vf24,384($16)\n"
    "    sqc2  $vf25,400($16)\n"
    "    sqc2  $vf26,416($16)\n"
    "    sqc2  $vf27,432($16)\n"
    "    sqc2  $vf28,448($16)\n"
    "    sqc2  $vf29,464($16)\n"
    "    sqc2  $vf30,480($16)\n"
    "    sqc2  $vf31,496($16)\n"
    /* Control words are 32-bit, VI values 16-bit. */
    "    lw    $2,512($17)\n    ctc2  $2,$vi16\n"
    "    lw    $2,516($17)\n    ctc2  $2,$vi17\n"
    "    lw    $2,520($17)\n    ctc2  $2,$vi18\n"
    "    lw    $2,524($17)\n    ctc2  $2,$vi20\n"
    "    lw    $2,528($17)\n    ctc2  $2,$vi21\n"
    "    lw    $2,532($17)\n    ctc2  $2,$vi22\n"
    "    lhu   $2,536($17)\n    ctc2  $2,$vi0\n"
    "    lhu   $2,538($17)\n    ctc2  $2,$vi1\n"
    "    lhu   $2,540($17)\n    ctc2  $2,$vi2\n"
    "    lhu   $2,542($17)\n    ctc2  $2,$vi3\n"
    "    lhu   $2,544($17)\n    ctc2  $2,$vi4\n"
    "    lhu   $2,546($17)\n    ctc2  $2,$vi5\n"
    "    lhu   $2,548($17)\n    ctc2  $2,$vi6\n"
    "    lhu   $2,550($17)\n    ctc2  $2,$vi7\n"
    "    lhu   $2,552($17)\n    ctc2  $2,$vi8\n"
    "    lhu   $2,554($17)\n    ctc2  $2,$vi9\n"
    "    lhu   $2,556($17)\n    ctc2  $2,$vi10\n"
    "    lhu   $2,558($17)\n    ctc2  $2,$vi11\n"
    "    lhu   $2,560($17)\n    ctc2  $2,$vi12\n"
    "    lhu   $2,562($17)\n    ctc2  $2,$vi13\n"
    "    lhu   $2,564($17)\n    ctc2  $2,$vi14\n"
    "    lhu   $2,566($17)\n    ctc2  $2,$vi15\n"
    "    li    $2,1\n"
    "1:  ld    $31,32($sp)\n"
    "    ld    $17,16($sp)\n"
    "    ld    $16,0($sp)\n"
    "    jr    $31\n"
    "     addiu $sp,$sp,48\n"
    ".end sceDevVu0PutCnd\n.set reorder\n"
);
