#include "kpriv.h"

static int topId = 0;
static int topSema;
static ThreadRequest topArg;
enum { WAKE, ROTATE, SUSPEND, THREAD_LIMIT = 256, PRIORITY_LIMIT = 128 };

/* Perform deferred operations at the highest thread priority. */
static void topThread(ThreadRequest *request)
{
    for (;;) {
        WaitSema(topSema);
        switch (request->operation) {
        case WAKE:
            WakeupThread(request->value);
            break;
        case ROTATE:
            RotateThreadReadyQueue(request->value);
            break;
        case SUSPEND:
            SuspendThread(request->value);
            break;
        default:
            kprintf("## internel error in libkernl.a!\n");
        }
    }
}

/* Start the high-priority worker and lower the calling thread's priority. */
int InitThread(void)
{
    static u_char stack[1024] __attribute__((aligned(16)));
    struct ThreadParam thread;
    struct SemaParam sem;
    if (topId > 0)
        return -1;
    sem.initCount = 0;
    sem.maxCount = THREAD_LIMIT - 1;
    topSema = CreateSema(&sem);
    if (topSema < 0)
        return -1;
    thread.entry = topThread;
    thread.stack = stack;
    thread.stackSize = sizeof(stack);
    thread.gpReg = &_gp;
    thread.initPriority = 0;
    topId = CreateThread(&thread);
    if (topId < 0) {
        DeleteSema(topSema);
        return -1;
    }
    StartThread(topId, &topArg);
    ChangeThreadPriority(GetThreadId(), 1);
    return topId;
}

/* The interrupt variant of GetThreadId is EE syscall -47. */
static __inline__ int currentThread(void)
{
    int id;
    __asm__ volatile("addiu $3,$0,-47\n\tsyscall\n\tmove %0,$2"
            : "=r"(id) : : "$2", "$3");
    return id;
}

/* Use the EE thread-ID syscall to defer self-wakeup. */
int iWakeupThread(int id)
{
    int self = currentThread();
    if (self != id)
        return _iWakeupThread(id);
    if ((u_int)self >= THREAD_LIMIT || !topId)
        return -1;
    topArg.operation = WAKE;
    topArg.value = self;
    iSignalSema(topSema);
    return self;
}

/* Ask the worker to rotate the queue at this priority. */
int iRotateThreadReadyQueue(int priority)
{
    if ((u_int)priority >= PRIORITY_LIMIT || !topId)
        return -1;
    topArg.operation = ROTATE;
    topArg.value = priority;
    iSignalSema(topSema);
    return priority;
}

/* Use the EE thread-ID syscall to defer self-suspension. */
int iSuspendThread(int id)
{
    int self = currentThread();
    if (self != id)
        return _iSuspendThread(id);
    if ((u_int)self >= THREAD_LIMIT || !topId)
        return -1;
    topArg.operation = SUSPEND;
    topArg.value = self;
    iSignalSema(topSema);
    return self;
}
