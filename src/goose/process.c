// process.c -- the list of the processes, the parts of the game that run side by side: a clock, a player, the camera

#include "common.h"

#define PROCESSES_IN_BLOCK 16                              // our name
#define STACK_SIZE 2048                                    // our name

static void add_process_block(void);
static int _proc_sort(void *a, void *b);

struct process_node *plist = NULL;                         // the processes that exist, in the order in which they get their turn
struct process_node *pfree = NULL;                         // nodes that wait for a use
struct process_node *cur_proc = NULL;                      // the one that is running
static int sort_processes = 0;                             // 1: a run_level has changed
int resource_mode = 0;                                     // 0: free nodes are made many at a time and kept. Nothing changes it.

/*
================
add_process_block

Makes new free nodes when none is left: 16 of them, or a single one, as resource_mode says
================
*/
static void add_process_block(void)
{
    struct process_node *pn;
    struct process_node *last;
    int i;

    last = NULL;
    if (resource_mode == 0) {
        for (i = 0; i < PROCESSES_IN_BLOCK; i++) {
            pn = memalign(64, sizeof(struct process_node));
            if (!pn) {
                return;
            }
            if (i == 0) {
                pfree = pn;
                pn->next = NULL;
                pn->prev = NULL;
            } else if (i == PROCESSES_IN_BLOCK - 1) {
                pn->next = NULL;
                pn->prev = last;
                last->next = pn;
            } else {
                pn->prev = last;
                pn->next = NULL;
                last->next = pn;
            }
            strcpy(pn->process_name, "FREEPROC");          // BUG: one letter too long, the closing 0 stands in entry_func
            pn->process_flags = 0;
            pn->process_id = 0;
            pn->process_data = NULL;
            last = pn;
        }
    } else {
        pfree = memalign(64, sizeof(struct process_node));
        if (pfree) {
            pn = pfree;
            pn->prev = NULL;
            pn->next = NULL;
            strcpy(pn->process_name, "FREEPROC");
            pn->process_flags = 0;
            pn->process_id = 0;
        }
    }
}

/*
================
create_process

Starts a process: from the next frame on, entry_func(args[0], args[1], args[2], args[3]) runs beside the others until it returns. id says which kind of process it is, for ending and
suspending several at once. A process that needs a larger stack than usual asks for astack more bytes. Returns NULL when there is no memory.
================
*/
struct process_node *create_process(char *name, int id, int *args, void (*entry_func)(), int astack)
{
    struct process_node *pn;

    pn = pfree;
    if (astack) {
        while (pn && (pn->process_flags & 8)) {
            pn = pn->next;
        }
    }
    if (!pn) {
        add_process_block();
        pn = pfree;
        if (!pn) {
            return NULL;
        }
    }

    if (!(pn->process_flags & 8)) {
        pn->process_data = euro_realloc(pn->process_data, astack + STACK_SIZE);
    }
    if (!pn->process_data) {
        return NULL;
    }

    if (pn == pfree) {
        pfree = pn->next;
        if (pfree) {
            pfree->prev = NULL;
        }
    } else {
        pn->prev->next = pn->next;
        if (pn->next) {
            pn->next->prev = pn->prev;
        }
    }

    pn->next = plist;
    pn->prev = NULL;
    if (plist) {
        plist->prev = pn;
    }
    plist = pn;

    pn->process_sleep_time = 1;
    pn->process_flags &= 8;
    pn->process_stack_ptr = &pn->process_data[astack + STACK_SIZE - 8];
    pn->process_id = id;
    pn->entry_func = entry_func;
    if (args) {
        pn->pargs[0] = *args++;
        pn->pargs[1] = *args++;
        pn->pargs[2] = *args++;
        pn->pargs[3] = *args++;
    }
    pn->process_exit = NULL;
    strncpy(pn->process_name, name, sizeof(pn->process_name));
    pn->run_level = 0;

    SetJumpPS2(pn->jb);
    pn->jb[JB_SP] = stacktop;
    pn->jb[JB_RA] = (unsigned int) entry_func;
    pn->pstacksize = 0;
    return pn;
}

/*
================
create_process_immediate

The same as create_process(), but the new process stands right behind the running one in the list and so gets its first turn in the same frame
================
*/
struct process_node *create_process_immediate(char *name, int id, int *args, void (*entry_func)(), int astack)
{
    struct process_node *pn;

    pn = pfree;
    if (astack) {
        while (pn && (pn->process_flags & 8)) {
            pn = pn->next;
        }
    }
    if (!pn) {
        add_process_block();
        pn = pfree;
        if (!pn) {
            return NULL;
        }
    }

    if (!(pn->process_flags & 8)) {
        pn->process_data = euro_realloc(pn->process_data, astack + STACK_SIZE);
    }
    if (!pn->process_data) {
        return NULL;
    }

    if (pn == pfree) {
        pfree = pn->next;
        if (pfree) {
            pfree->prev = NULL;
        }
    } else {
        pn->prev->next = pn->next;
        if (pn->next) {
            pn->next->prev = pn->prev;
        }
    }

    pn->prev = cur_proc;
    pn->next = cur_proc->next;
    if (pn->next) {
        pn->next->prev = pn;
    }
    if (pn->prev) {
        pn->prev->next = pn;
    }

    pn->process_sleep_time = 1;
    pn->process_flags &= 8;
    pn->process_stack_ptr = &pn->process_data[astack + STACK_SIZE - 8];
    pn->process_id = id;
    pn->entry_func = entry_func;
    if (args) {
        pn->pargs[0] = *args++;
        pn->pargs[1] = *args++;
        pn->pargs[2] = *args++;
        pn->pargs[3] = *args++;
    }
    pn->process_exit = NULL;
    strncpy(pn->process_name, name, sizeof(pn->process_name));
    pn->run_level = 0;

    SetJumpPS2(pn->jb);
    pn->jb[JB_SP] = stacktop;
    pn->jb[JB_RA] = (unsigned int) entry_func;
    pn->pstacksize = 0;
    return pn;
}

/*
================
delete_process

Takes a process off the list, without a call of its process_exit(). When it is the running one, the process in front of it counts as running, so that the one behind it is next.
================
*/
void delete_process(struct process_node *pn)
{
    if (pn == cur_proc) {
        cur_proc = pn->prev;
    }

    if (pn == plist) {
        plist = pn->next;
        if (plist) {
            plist->prev = NULL;
        }
    } else if (!pn->next) {
        pn->prev->next = NULL;
    } else {
        pn->prev->next = pn->next;
        pn->next->prev = pn->prev;
    }

    if (resource_mode == 0 || (pn->process_flags & 8)) {
        pn->next = pfree;
        pn->prev = NULL;
        if (pfree) {
            pfree->prev = pn;
        }
        pfree = pn;
    } else {
        free(pn->process_data);
        pn->process_data = NULL;
        free(pn);
    }
}

/*
================
add_sleep_process_id

Lets all processes with this id sleep for ticks more frames
================
*/
void add_sleep_process_id(int id, short ticks)
{
    struct process_node *pn;

    pn = plist;
    while (pn) {
        if (id == pn->process_id) {
            pn->process_sleep_time += ticks;
        }
        pn = pn->next;
    }
}

/*
================
suspend_self

Stops the running process until somebody calls resume_process() for it
================
*/
void suspend_self(void)
{
    if (cur_proc) {
        cur_proc->process_sleep_time |= 0x8000;
        sleep(1);
    }
}

/*
================
suspend_process

Stops a process: with the highest bit set its sleep time is negative, and it isn't counted down
================
*/
void suspend_process(struct process_node *p)
{
    struct process_node *lst;

    lst = plist;
    while (lst) {
        if (p == lst) {
            lst->process_sleep_time |= 0x8000;
            break;
        }
        lst = lst->next;
    }
}

/*
================
resume_process

Lets a suspended process sleep the rest of its time and go on
================
*/
void resume_process(struct process_node *p)
{
    struct process_node *lst;

    lst = plist;
    while (lst) {
        if (lst == p) {
            lst->process_sleep_time &= 0x7FFF;
            break;
        }
        lst = lst->next;
    }
}

/*
================
resume_all
================
*/
void resume_all(void)
{
    struct process_node *lst;

    lst = plist;
    while (lst) {
        lst->process_sleep_time &= 0x7FFF;
        lst = lst->next;
    }
}

/*
================
existp

Returns the first process whose id is the given one in the bits of mask, or NULL
================
*/
struct process_node *existp(int process_id, int mask)
{
    struct process_node *ptr;

    ptr = plist;
    process_id &= mask;
    while (ptr) {
        if ((ptr->process_id & mask) == process_id) {
            return ptr;
        }
        ptr = ptr->next;
    }
    return ptr;
}

/*
================
nbakill

Ends another process, if it still exists. Its process_exit() is called with cause before.
================
*/
void nbakill(struct process_node *proc, int cause)
{
    process_node_t *p_list;
    int is_on_list;

    is_on_list = 0;
    p_list = plist;
    while (p_list) {
        if (proc == p_list) {
            is_on_list = 1;
            break;
        }
        p_list = p_list->next;
    }
    if (!is_on_list) {
        return;
    }

    if (proc->process_exit) {
        proc->process_exit(proc, cause);
    }
    delete_process(proc);
}

/*
================
kill_current

Takes the running process off the list. It goes on until it returns to process_dispatch(): die() does both.
================
*/
void kill_current(int cause)
{
    if (cur_proc->process_exit) {
        cur_proc->process_exit(cur_proc, cause);
    }
    delete_process(cur_proc);
}

/*
================
killall

Ends all processes but the running one whose id is the given one in the bits of mask. Bit 0x8000 of the id always counts.
================
*/
void killall(int process_id, int mask)
{
    struct process_node *ptr;
    struct process_node *nxt;

    mask |= 0x8000;
    ptr = plist;
    while (ptr) {
        nxt = ptr->next;
        if ((ptr->process_id & mask) == (process_id & mask) && ptr != cur_proc) {
            nbakill(ptr, 2);
        }
        ptr = nxt;
    }
}

/*
================
suspend_multiple_processes

Stops all processes but the running one whose id is the given one in the bits of mask
================
*/
void suspend_multiple_processes(int id, int mask)
{
    struct process_node *pn;
    struct process_node *ps;

    pn = plist;
    while (pn) {
        ps = pn->next;
        if ((pn->process_id & mask) == id && pn != cur_proc) {
            suspend_process(pn);
        }
        pn = ps;
    }
}

/*
================
resume_multiple_processes
================
*/
void resume_multiple_processes(int id, int mask)
{
    struct process_node *pn;
    struct process_node *ps;

    pn = plist;
    while (pn) {
        ps = pn->next;
        if ((pn->process_id & mask) == id) {
            resume_process(pn);
        }
        pn = ps;
    }
}

/*
================
set_process_run_level

Gives a process its place in the order of a frame: those with a small level get their turn first. The list is sorted at the end of the frame.
================
*/
void set_process_run_level(process_node_t *proc, int level)
{
    process_node_t *plst;

    plst = plist;
    while (plst) {
        if (plst == proc) {
            plst->run_level = level;
            sort_processes = 1;
            return;
        }
        plst = plst->next;
    }
}

/*
================
_proc_sort

Compares two processes for qsort()
================
*/
static int _proc_sort(void *a, void *b)
{
    process_node_t *pa;
    process_node_t *pb;

    pa = *(process_node_t **) a;
    pb = *(process_node_t **) b;
    return pa->run_level - pb->run_level;
}

/*
================
do_process_sort

Sorts the processes by their run_level, if one of these has changed
================
*/
void do_process_sort(void)
{
    int count;
    int i;
    process_node_t *plst;
    process_node_t **pptr;

    if (sort_processes) {
        sort_processes = 0;
        if (plist && plist->next) {
            count = 0;
            plst = plist;
            while (plst) {
                count++;
                plst = plst->next;
            }

            pptr = memalign(64, count * sizeof(process_node_t *));
            if (pptr) {
                plst = plist;
                count = 0;
                while (plst) {
                    pptr[count++] = plst;
                    plst = plst->next;
                }

                qsort(pptr, count, sizeof(process_node_t *), (int (*)(const void *, const void *)) _proc_sort);
                for (i = 0; i < count; i++) {
                    if (i == 0) {
                        pptr[i]->prev = NULL;
                        pptr[i]->next = pptr[i + 1];
                    } else if (i == count - 1) {
                        pptr[i]->prev = pptr[i - 1];
                        pptr[i]->next = NULL;
                    } else {
                        pptr[i]->prev = pptr[i - 1];
                        pptr[i]->next = pptr[i + 1];
                    }
                }
                plist = pptr[0];
                free(pptr);
            }
        }
    }
}

/*
================
clear_free_process_list

Gives the free nodes back to the memory, but for those of prealloc_processes()
================
*/
void clear_free_process_list(void)
{
    process_node_t *p;
    process_node_t *next;
    process_node_t *keep;

    keep = NULL;
    p = pfree;
    while (p) {
        next = p->next;
        if (!(p->process_flags & 8)) {
            if (p->process_data) {
                free(p->process_data);
            }
            free(p);
        } else {
            p->next = keep;
            p->prev = NULL;
            if (keep) {
                keep->prev = p;
            }
            keep = p;
        }
        p = next;
    }
    pfree = keep;
}

/*
================
prealloc_processes

Makes count free nodes at the start of the program, each with a stack of the usual size. Flag 8 marks them.
================
*/
void prealloc_processes(int count)
{
    struct process_node *pn;
    struct process_node *last;
    char *ppd;
    int i;

    last = NULL;
    if (resource_mode == 0) {
        if (!plist && !pfree) {
            pn = memalign(64, count * sizeof(struct process_node));
            if (pn) {
                ppd = memalign(64, count * STACK_SIZE);
                for (i = 0; i < count; i++, pn++) {
                    if (i == 0) {
                        pfree = pn;
                        pn->prev = NULL;
                        pn->next = NULL;
                    } else {
                        pn->prev = last;
                        pn->next = NULL;
                        last->next = pn;
                    }
                    strcpy(pn->process_name, "FREEPROC");
                    pn->process_flags = 8;
                    pn->process_id = 0;
                    pn->process_data = ppd;
                    ppd += STACK_SIZE;
                    last = pn;
                }
            }
        }
    }
}
