#ifndef LIBMTAP_H
#define LIBMTAP_H
#include "sifrpc.h"
int sceMtapGetModVersion(void);
static void DPRINT(const char *, ...);
void exit(int);

/* guess: Signatures absent from the game declarations follow the calls. */
int sceMtapInit(void);
int sceMtapPortOpen(int port);
int sceMtapPortClose(int port);
int sceMtapGetConnection(int port);
int sceMtapChangeThreadPriority(int priority, int priority2);
#endif
