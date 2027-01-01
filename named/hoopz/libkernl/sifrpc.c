#include "rpcpriv.h"
#include "eeintr.h"

/* Unlink a server with interrupts disabled. Return its predecessor, or the server itself for the head. */
sceSifServeData *sceSifRemoveRpc(sceSifServeData *server, sceSifQueueData *queue)
{
    sceSifServeData *p;
    sceSifServeData *head = queue->link;

    DI();
    p = head;
    if (p == server) {
        queue->link = p->link;
    } else {
        while (p) {
            if (p->link == server) {
                p->link = server->link;
                break;
            }
            p = p->link;
        }
    }
    EI();
    return p;
}
