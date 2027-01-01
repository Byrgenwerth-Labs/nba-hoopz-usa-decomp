#ifndef SIFRPC_H
#define SIFRPC_H
#include "ee.h"

/* SDK declarations from the game project's include/types.h. */
struct _sif_rpc_data {
    void *paddr;
    unsigned int pid;
    int tid;
    unsigned int mode;
};
typedef struct _sif_rpc_data sceSifRpcData;
typedef void (*sceSifEndFunc)();
struct _sif_client_data {
    struct _sif_rpc_data rpcd;
    unsigned int command;
    void *buff;
    void *cbuff;
    sceSifEndFunc func;
    void *para;
    struct _sif_serve_data *serve;
};
typedef struct _sif_client_data sceSifClientData;
void sceSifInitRpc(int mode);
int sceSifBindRpc(sceSifClientData *client, u_int id, u_int mode);
int sceSifCallRpc(sceSifClientData *client, u_int cmd, u_int mode,
                  void *send, int sendSize, void *recv, int recvSize,
                  sceSifEndFunc done, void *arg);
int sceSifCheckStatRpc(sceSifRpcData *rpc);
void sceSifWriteBackDCache(void *buf, int size);
int printf(const char *fmt, ...);
int kprintf(const char *fmt, ...);
void *memcpy(void *dest, const void *src, unsigned int len);
void *memset(void *dest, int value, unsigned int len);
#define SIF_NOWAIT 1
#endif
