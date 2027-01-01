#include "libmtap.h"

static char __ps2_libinfo__[16] = "PsIIlibmtap 2000";

/* Ignore the debug message. */
static void DPRINT(const char *format, ...)
{
}

static sceSifClientData port_open, port_close, get_connection, change_priority, module_version;
static int sif_buffer[32] __attribute__((aligned(64)));
enum { MTAP_OPEN = 0x80000901, MTAP_CLOSE, MTAP_CONNECTION, MTAP_PRIORITY,
       MTAP_VERSION, MTAP_MAJOR = 3, MTAP_MINOR = 0, MTAP_REQUEST = 1,
       MTAP_RETRY_DELAY = 0x10000 };

/* Retry while the server is still coming up. */
#define BIND_SERVICE(client, service) \
    for (;;) { \
        int delay; \
        if (sceSifBindRpc(&(client), service, 0) < 0) { \
            DPRINT("libmtap: bind failed\n"); \
            exit(-1); \
        } \
        if ((client).serve) \
            break; \
        for (delay = MTAP_RETRY_DELAY; delay--; ) \
            ; \
    }

/* Bind the five services and check the module's major version. */
int sceMtapInit(void)
{
    int version;
    sceSifInitRpc(0);
    BIND_SERVICE(port_open, MTAP_OPEN);
    BIND_SERVICE(port_close, MTAP_CLOSE);
    BIND_SERVICE(get_connection, MTAP_CONNECTION);
    BIND_SERVICE(change_priority, MTAP_PRIORITY);
    BIND_SERVICE(module_version, MTAP_VERSION);
    version = sceMtapGetModVersion();
    if ((version >> 8) != MTAP_MAJOR) {
        printf("libmtap: Module version mismatch ");
        printf("[libmtap.a = %d.%d, mtapman.irx = %d.%d]\n",
               MTAP_MAJOR, MTAP_MINOR, version >> 8, version & 255);
        return 0;
    }
    return 1;
}

/* Open a multitap port. */
int sceMtapPortOpen(int port)
{
    sif_buffer[0] = port;
    if (sceSifCallRpc(&port_open, MTAP_REQUEST, 0, sif_buffer, sizeof(sif_buffer),
                      sif_buffer, sizeof(sif_buffer), NULL, NULL) < 0) {
        DPRINT("sceMtapPortOpen: rpc error\n");
        return 0;
    }
    return sif_buffer[1];
}

/* Close a multitap port. */
int sceMtapPortClose(int port)
{
    sif_buffer[0] = port;
    if (sceSifCallRpc(&port_close, MTAP_REQUEST, 0, sif_buffer, sizeof(sif_buffer),
                      sif_buffer, sizeof(sif_buffer), NULL, NULL) < 0) {
        DPRINT("sceMtapPortClose: rpc error\n");
        return 0;
    }
    return sif_buffer[1];
}

/* Query the connection on a port. */
int sceMtapGetConnection(int port)
{
    sif_buffer[0] = port;
    if (sceSifCallRpc(&get_connection, MTAP_REQUEST, 0, sif_buffer, sizeof(sif_buffer),
                      sif_buffer, sizeof(sif_buffer), NULL, NULL) < 0) {
        DPRINT("sceMtapGetConnection: rpc error\n");
        return 0;
    }
    return sif_buffer[1];
}

/* Change the two multitap thread priorities. */
int sceMtapChangeThreadPriority(int priority, int priority2)
{
    sif_buffer[0] = priority;
    sif_buffer[1] = priority2;
    if (sceSifCallRpc(&change_priority, MTAP_REQUEST, 0, sif_buffer, sizeof(sif_buffer),
                      sif_buffer, sizeof(sif_buffer), NULL, NULL) < 0) {
        DPRINT("sceMtapChangeThreadPriority: rpc error\n");
        return 0;
    }
    return sif_buffer[2];
}

/* Read the version of mtapman.irx. */
int sceMtapGetModVersion(void)
{
    if (sceSifCallRpc(&module_version, MTAP_REQUEST, 0, sif_buffer, sizeof(sif_buffer),
                      sif_buffer, sizeof(sif_buffer), NULL, NULL) < 0) {
        DPRINT("sceMtapGetModVersion: rpc error\n");
        return 0;
    }
    return sif_buffer[0];
}
