/* Writing an input stream's pending run: its header byte, the changed values
 * and, past 7 repeats, the repeat count in one to four bytes. */
#include "input_stream.h"

void input_stream_put_run(struct InputStream *stream)
{
    unsigned char *base, *p;
    int repeat, n;
    unsigned char flags;
    unsigned char analog, buttons, steer, pedals;
    int high, mid;

    base = stream->data;
    n = stream->offset;
    repeat = stream->repeat;
    p = base + n;
    flags = stream->flags;
    analog = stream->pad_flags;
    buttons = stream->buttons;
    steer = stream->steer;
    pedals = stream->pedals;
    flags = (flags & 0xf8) | (repeat & 7);
    if (repeat >= 8)
        flags |= 0x80;
    *p++ = flags;
    if (flags & 8)
        *p++ = analog;
    if (flags & 16)
        *p++ = buttons;
    if (flags & 32)
        *p++ = steer;
    if (flags & 64)
        *p++ = pedals;
    if (flags & 128) {
        repeat >>= 3;
        high = 0;
        mid = 0;
        if (repeat <= 0x1fffff) {
            if (repeat >= 0x4000) {
                high = 0xc0;
                goto three;
            }
            if (repeat >= 0x80) {
                mid = 0x80;
                goto two;
            }
            goto one;
        }
        *p++ = (repeat >> 24) | 0xe0;
    three:
        *p++ = (repeat >> 16) | high;
    two:
        *p++ = (repeat >> 8) | mid;
    one:
        *p++ = repeat;
    }
    n = p - base;
    stream->offset = n;
    stream->size = n;
    if (n >= 8184)
        stream->ended = 1;
}
