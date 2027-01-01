#include "ee.h"

/* Field names ours, following the newlib monitor interface. */
struct meminfo { u_int size, icsize, dcsize; };
extern void SetVSyncFlag(int *, u_long *);
extern char _end[];
extern char *EndOfHeap(void);
extern int *__errno(void);
extern void print(char *);
