/* Playing an input stream back into a pad, a frame at a time. */
#include "input_stream.h"

void input_stream_play(struct InputStream *stream, PlayerPad *pad)
{
    unsigned int analog, buttons, steer, pedals;
    int repeat, remaining;
    unsigned char *p, *base;
    unsigned int flags;

    if (!stream)
        return;
    remaining = stream->remaining;
    remaining--;
    if (stream->ended)
        return;

    stream->remaining = remaining;
    if (remaining == 0) {
        stream->ended = 1;
        stream->repeat = 0;
        return;
    }
    analog = stream->pad_flags;
    buttons = stream->buttons;
    steer = stream->steer;
    repeat = stream->repeat;
    pedals = stream->pedals;
    if (repeat-- <= 0) {
        base = stream->data;
        p = base + stream->offset;
        flags = *p++;
        stream->flags = flags;
        if (flags & 8)
            stream->pad_flags = analog = *p++;
        if (flags & 16)
            stream->buttons = buttons = *p++;
        if (flags & 32)
            stream->steer = steer = *p++;
        if (flags & 64)
            stream->pedals = pedals = *p++;
        repeat = 0;
        if (flags & 128) {
            repeat = *p++;
            if (repeat & 0x80) {
                repeat &= 0x7f;
                repeat <<= 8;
                repeat |= *p++;
                if (repeat & 0x4000) {
                    repeat &= 0x3fff;
                    repeat <<= 8;
                    repeat |= *p++;
                    if (repeat & 0x200000) {
                        repeat &= 0x1fffff;
                        repeat <<= 8;
                        repeat |= *p++;
                    }
                }
            }
            repeat <<= 3;
        }
        repeat |= flags & 7;
        stream->offset = p - base;
    }
    stream->repeat = repeat;
    pad->analog = analog;
    pad->buttons = (pad->buttons & 0xff00) | buttons;
    pad->steer = steer;
    pad->throttle = pedals & 15;
    pad->brake = pedals >> 4;
}
