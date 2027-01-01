// msin.c -- append MIDI messages to the output group
#include "../../../include/types.h"

enum { OUTPUT = 1, STATUS = 0xf0, EXCLUSIVE = 0xf0, END_EXCLUSIVE = 0xf7 };

/* Each output needs room for at least a stream header. */
int sceMSIn_Init(sceCslCtx *ctx)
{
    sceCslMidiStream *stream;
    int port;

    if (ctx && ctx->buffGrpNum >= 2 && ctx->buffGrp &&
        ctx->buffGrp[OUTPUT].buffNum && ctx->buffGrp[OUTPUT].buffCtx) {
        for (port = 0; port < ctx->buffGrp[OUTPUT].buffNum; port++) {
            stream = ctx->buffGrp[OUTPUT].buffCtx[port].buff;
            if (!stream || stream->buffsize < sizeof(*stream)) {
                return -1;
            }
        }
        return 0;
    }
    return -1;
}

/* The tick callback always succeeds. */
int sceMSIn_ATick(void)
{
    return 0;
}

/* The load callback always succeeds. */
int sceMSIn_Load(void)
{
    return 0;
}

/* Append one complete message or leave the stream unchanged. */
static int put_message(sceCslCtx *ctx, u_int port, const u_char *data, u_int size)
{
    sceCslBuffGrp *group;
    sceCslMidiStream *stream;
    u_char *dest;

    if (!ctx) {
        return -1;
    }
    group = &ctx->buffGrp[OUTPUT];
    if (port >= group->buffNum) {
        return -1;
    }
    stream = group->buffCtx[port].buff;
    if (stream->validsize + size + sizeof(*stream) > stream->buffsize) {
        return -1;
    }
    dest = stream->data + stream->validsize;
    stream->validsize += size;
    while (size--) {
        *dest++ = *data++;
    }
    return 0;
}

/* The low byte holds the status and channel. Note off takes two bytes here. */
int sceMSIn_PutMsg(sceCslCtx *ctx, int port, u_int msg)
{
    u_int size;

    switch (msg & STATUS) {
    case 0x80:
    case 0xc0:
    case 0xd0:
        size = 2;
        break;
    case 0x90:
    case 0xa0:
    case 0xb0:
    case 0xe0:
        size = 3;
        break;
    default:
        return -1;
    }
    return put_message(ctx, port, (u_char *)&msg, size);
}

/* Send through the first end-of-exclusive byte within the supplied limit. */
int sceMSIn_PutExcMsg(sceCslCtx *ctx, int port, const u_char *msg, u_int limit)
{
    const u_char *p = msg;
    u_int size;

    if (*p++ != EXCLUSIVE) {
        return -1;
    }
    for (size = 2; size <= limit; size++) {
        if (*p++ == END_EXCLUSIVE) {
            return put_message(ctx, port, msg, size);
        }
    }
    return -1;
}

/* The first byte selects a five-byte message or the entire structure. */
int sceMSIn_PutHsMsg(sceCslCtx *ctx, int port, const sceMSInHsMsg *msg)
{
    int size;

    switch (msg->d[0]) {
    case 0xf9:
        size = 5;
        break;
    case 0xfd:
        size = sizeof(*msg);
        break;
    default:
        return -1;
    }
    return put_message(ctx, port, msg->d, size);
}
