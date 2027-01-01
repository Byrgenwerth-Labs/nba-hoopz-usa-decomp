#ifndef LIBMTAP_H
#define LIBMTAP_H
#include "sifrpc.h"
int sceMtapGetModVersion(void);
void DPRINT(const char *, ...);
void exit(int);

/* Reconstructed entry points. Signatures without game declarations are guesses. */
int sceMtapInit(void);
int sceMtapPortOpen(int port);
int sceMtapPortClose(int port);
int sceMtapGetConnection(int port);
int sceMtapChangeThreadPriority(int priority, int priority2);
#endif
