/* Recording a player's pad into an input stream, a frame at a time. */
#include "input_stream.h"

void input_stream_record(struct InputStream *stream, PlayerPad *pad)
{
    int length;
    unsigned short ended;
    int flags;
    int buttons;
    int analog;
    int steer;
    unsigned char throttle;
    unsigned char brake;
    int low;
    int high;
    int repeat;
    int pedals;

    if (stream == 0) {
        return;
    }
    length = stream->length;
    ended = stream->ended;
    length++;
    if (ended != 0) {
        return;
    }
    stream->length = length;
    flags = 0x78;
    if (pad->connected != 0) {
        analog = pad->analog;
        buttons = (unsigned char)pad->buttons;
        steer = (unsigned char)pad->steer;
        throttle = pad->throttle;
        brake = pad->brake;
        low = throttle & 0xf;
        high = brake & 0xf;
    } else {
        analog = 0;
        buttons = 0;
        steer = 0;
        low = 0;
        high = 0;
    }
    high <<= 4;
    repeat = stream->repeat;
    pedals = low | high;
    if (repeat >= 0) {
        flags &= ~0x78;
        if ((analog & 0xff) != stream->pad_flags) {
            flags |= 8;
        }
        if ((buttons & 0xff) != stream->buttons) {
            flags |= 0x10;
        }
        if ((steer & 0xff) != stream->steer) {
            flags |= 0x20;
        }
        if ((pedals & 0xff) != stream->pedals) {
            flags |= 0x40;
        }
        if ((flags & 0x78) == 0) {
            stream->repeat = repeat + 1;
            return;
        }
        input_stream_put_run(stream);
    }
    stream->flags = flags;
    stream->pad_flags = analog;
    stream->buttons = buttons;
    stream->steer = steer;
    stream->pedals = pedals;
    stream->repeat = 0;
}
