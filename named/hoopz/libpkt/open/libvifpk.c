#include "packet.h"

/* Save the tag so the packet length can be filled in later. */
void sceVif1PkOpenGifTag(sceVif1Packet *packet, u_long128 tag)
{
    u_long128 *next = (u_long128 *)packet->pCurrent;

    *next = tag;
    packet->pGifTag = (u_long *)next;
    packet->pCurrent = (u_int *)(next + 1);
}
