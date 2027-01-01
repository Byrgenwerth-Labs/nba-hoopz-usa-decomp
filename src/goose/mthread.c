// mthread.c -- processes that take turns: each one runs until it sleeps

#include "common.h"

static int __draw = 1;
unsigned int stacktop = 0x1DE6A8;                          // the stack that all processes use while they run

/*
================
sleep

Lets the others run and comes back after t frames. The stack is copied into the process's node meanwhile.
================
*/
void sleep(int t)
{
    int back;                                              // our name

    cur_proc->process_sleep_time = t;
    back = SetJumpPS2(cur_proc->jb);
    if (back) {
        return;
    }
    cur_proc->pstacksize = stacktop - cur_proc->jb[JB_SP];
    memcpy(cur_proc->pstack, (void *) (stacktop - cur_proc->pstacksize), cur_proc->pstacksize + 8);
    LongJumpPS2(despatchjb, 1);
}

/*
================
die

Ends the process that calls it
================
*/
void die(int cause)
{
    kill_current(cause);
    LongJumpPS2(despatchjb, 1);
}

struct process_node *loadret_proc = NULL;                  // the process that was running, while something is loaded

/*
================
process_dispatch

The loop of the whole program. For each frame it wakes the processes whose time has come, one after the other, and then draws the picture. Loading that a process asked for is done in
between.
================
*/
void process_dispatch(void)
{
    unsigned long value;

    while (!QuitApp) {
        if (!SuspendGame) {
            InitCode();
            load_gamma_table();

            cur_proc = plist;
            while (cur_proc) {
                if (!(cur_proc->process_flags & 0x10)) {
                    if (cur_proc->process_sleep_time > 0) {
                        cur_proc->process_sleep_time--;
                        if (cur_proc->process_sleep_time == 0) {
                            value = SetJumpPS2(despatchjb);
                            if (value == 0) {
                                memcpy((void *) (stacktop - cur_proc->pstacksize), cur_proc->pstack, cur_proc->pstacksize + 8);
                                LongJumpPS2(cur_proc->jb, 1);
                            }
                        }
                    }
                }

                loadret_proc = cur_proc;
                if (cur_proc) {
                    cur_proc = cur_proc->next;
                } else {
                    cur_proc = plist;
                }

                if (SS_StopFlag) {
                    SS_StopAllReal();
                    cur_proc = loadret_proc;
                    loadret_proc = NULL;
                }
                if (loadingflag) {
                    realFS_LoadFile();
                    cur_proc = loadret_proc;
                    loadret_proc = NULL;
                }
                if (SS_TuneStart) {
                    SS_TuneStart = 0;
                    SS_BankLoadReal();
                    cur_proc = loadret_proc;
                    loadret_proc = NULL;
                }
                if (movflag) {
                    movmain();
                    movflag = 0;
                }
            }

            do_process_sort();
            EndCode();
            adpcm2();
            scan_switches();
        }

        GS_RenderStart();
        if (!SuspendGameDraw) {
            draw_3d_objects();
            draw_sprites();
        }
        GS_RenderEnd();
    }
}

jmp_buf_ps2 despatchjb;

/*
================
qcreate

Makes a process that begins with entry_func(arg1, arg2, arg3, arg4)
================
*/
struct process_node *qcreate(char *name, int process_id, void (*entry_func)(), int arg1, int arg2, int arg3, int arg4)
{
    int args[4];

    args[0] = arg1;
    args[1] = arg2;
    args[2] = arg3;
    args[3] = arg4;
    return create_process(name, process_id, args, entry_func, 0);
}

/*
================
iqcreate

The same as qcreate(), but the process gets its first turn in the same frame, right behind the running one
================
*/
struct process_node *iqcreate(char *name, int process_id, void (*entry_func)(), int arg1, int arg2, int arg3, int arg4)
{
    int args[4];

    args[0] = arg1;
    args[1] = arg2;
    args[2] = arg3;
    args[3] = arg4;
    return create_process_immediate(name, process_id, args, entry_func, 0);
}

unsigned char stack[32768];

/*
================
draw_enable

Nothing reads what it sets
================
*/
void draw_enable(int val)
{
    __draw = val;
}
