// vobuf.c -- the decoded pictures that wait to be shown (after Sony's sample code)

#include "common.h"

/*
================
voBufCreate

Sets the queue up with room for size frames
================
*/
void voBufCreate(VoBuf *f, VoData *data, VoTag *tag, int size)
{
    int i;

    f->data = data;
    f->tag = tag;
    f->size = size;
    f->count = 0;
    f->write = 0;

    for (i = 0; i < size; i++) {
        f->tag[i].status = 0;
    }
}

/*
================
voBufDelete

Does nothing because the caller owns both arrays
================
*/
void voBufDelete(VoBuf *f)
{
}

/*
================
voBufReset

Empties the queue
================
*/
void voBufReset(VoBuf *f)
{
    f->count = 0;
    f->write = 0;
}

/*
================
voBufIsFull

Returns 1 if there is no room for another frame and 0 otherwise
================
*/
int voBufIsFull(VoBuf *f)
{
    return f->count == f->size;
}

/*
================
voBufIncCount

Puts the frame that was just filled into the queue
================
*/
void voBufIncCount(VoBuf *f)
{
    DISABLE_INTERRUPTS();
    f->tag[f->write].status = 2;
    f->count++;
    f->write = (f->write + 1) % f->size;

    ENABLE_INTERRUPTS();
}

/*
================
voBufGetData

Returns the frame to fill next, or NULL when the queue is full
================
*/
VoData *voBufGetData(VoBuf *f)
{
    return voBufIsFull(f) ? NULL : &f->data[f->write];
}

/*
================
voBufIsEmpty

Returns 1 if no frames are waiting for display and 0 otherwise
================
*/
int voBufIsEmpty(VoBuf *f)
{
    return f->count == 0;
}

/*
================
voBufGetTag

Returns the tag of the oldest frame in the queue, or NULL when it is empty
================
*/
VoTag *voBufGetTag(VoBuf *f)
{
    return voBufIsEmpty(f) ? NULL : &f->tag[(f->write - f->count + f->size) % f->size];
}

/*
================
voBufDecCount

Takes the oldest frame off the queue
================
*/
void voBufDecCount(VoBuf *f)
{
    if (f->count > 0) {
        f->count--;
    }
}
