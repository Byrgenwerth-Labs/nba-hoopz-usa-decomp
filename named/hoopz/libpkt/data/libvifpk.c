#include "packet.h"

/* GS data can start at a word boundary. */
void sceVif1PkAddGsData(sceVif1Packet *packet, u_long data)
{
    u_int *next = packet->pCurrent;

    *next++ = (int)data;
    *next = (long)data >> 32;
    packet->pCurrent = next + 1;
}
