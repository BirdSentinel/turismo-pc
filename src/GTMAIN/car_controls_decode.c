#include "input_stream.h"

static short k_gtmain_replay_throttle_lut[16] = {
    0x0000, 0x0111, 0x0222, 0x0333, 0x0444, 0x0555, 0x0666, 0x0777,
    0x0889, 0x099a, 0x0aab, 0x0bbb, 0x0ccd, 0x0dde, 0x0eef, 0x1000,
};
extern signed char g_gtmain_prestart_gear_select;

typedef struct {
    short flags;
    short steer;
    short brake;
    short throttle;
    signed char f8;
    signed char f9;
    signed char fA;
} DecodedCarControls;

void decode_car_controls(DecodedCarControls *dst, PlayerPad *pad, int mode, struct InputStream *input)
{
    unsigned short buttons;
    int flags;
    int steer;
    int val;

    if (g_gtmain_prestart_gear_select != 0) {
        pad->steer = 0;
        pad->throttle = 0;
        pad->brake = 0;
        pad->buttons &= 0xff00;
    }
    switch (mode) {
    case 0:
    case 1:
        input_stream_record(input, pad);
        break;
    case 2:
        input_stream_play(input, pad);
        break;
    }
    buttons = pad->buttons;
    flags = pad->analog;
    dst->f9 = (buttons >> 4) & 1;
    dst->fA = (buttons >> 7) & 1;
    dst->f8 = ((buttons >> 5) & 1) - ((buttons >> 6) & 1);
    dst->flags = flags;
    if ((flags & 1) == 0) {
        steer = 0;
        if (buttons & 1) {
            steer += 2;
        }
        if (buttons & 2) {
            steer -= 2;
        }
    } else {
        steer = pad->steer;
        steer <<= 6;
        steer = -steer;
    }
    dst->steer = steer;
    if ((flags & 2) == 0) {
        val = (buttons >> 2) & 1;
    } else {
        val = k_gtmain_replay_throttle_lut[pad->throttle & 0xf];
    }
    dst->throttle = val;
#if defined(VERSION_US) || defined(VERSION_EU)
    if ((flags & 4) == 0)
#else
    if ((flags & 2) == 0)
#endif
    {
        val = (buttons >> 3) & 1;
    } else {
        val = k_gtmain_replay_throttle_lut[pad->brake & 0xf];
    }
    dst->brake = val;
}
