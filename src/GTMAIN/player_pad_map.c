static int scale_analog_pedal(int a0, int a1, unsigned char *a2, unsigned char *a3, int a4)
{
    int v, lo, hi;
    if (a0 < 16) {
        return 0;
    }
    v = *(a2 + (a0 & 0xf) + 4);
    lo = a3[0];
    hi = a3[1];
    if (v < lo) {
        v = lo;
    } else if (v > hi) {
        v = hi;
    }
    v = ((v - lo) * 15) / (hi - lo);
    if (a4 != 0 && hi < 128) {
        v = 15 - v;
    }
    return v;
}

typedef struct {
    unsigned char before_raw_padding[6];
    unsigned short raw;
    unsigned char before_buttons_padding[0x48];
    unsigned short buttons;
    unsigned char analog_mask;
    signed char steer;
    unsigned char accel;
    unsigned char brake;
} PlayerControllerState;

void reset_player_pad_axes();

void map_player_pad_inputs(PlayerControllerState *pad, unsigned char *raw_buf, unsigned char *map, unsigned char *steer_cal, unsigned char *accel_cal, unsigned char *brake_cal, int flag)
{
    int steer_cfg;
    int buttons;

    reset_player_pad_axes(pad);
    steer_cfg = map[2];
    buttons = pad->buttons;
    if (steer_cfg < 16) {
        unsigned short raw = pad->raw;
        if (raw & 0x80) {
            buttons |= 1;
        }
        if (raw & 0x20) {
            buttons |= 2;
        }
        if ((buttons & 3) == 3) {
            buttons &= ~3;
        }
    } else {
        int val = (raw_buf + (steer_cfg & 0xf))[4];
        int center = steer_cal[0];
        int range = steer_cal[2];
        int dead = steer_cal[1];
        int neg = 0;

        val -= center;
        if (val < 0) {
            val = -val;
            neg = 1;
        }
        range -= dead;
        val -= dead;
        if (range == 0) {
            range = 1;
        }
        if (val < 0) {
            val = 0;
        } else if (val >= range) {
            val = range;
        }
        val = (val << 6) / range;
        if (neg) {
            val = -val;
        }
        pad->steer = val;
        pad->analog_mask |= 1;
    }
    pad->buttons = buttons;

    pad->accel = scale_analog_pedal(map[3], pad, raw_buf, accel_cal, flag);
    pad->brake = scale_analog_pedal(map[4], pad, raw_buf, brake_cal, flag);
    if (map[3] >= 16) {
        pad->analog_mask |= 2;
    }
    if (map[4] >= 16) {
        pad->analog_mask |= 4;
    }

    {
        unsigned short btn = pad->buttons;
        unsigned short raw = pad->raw;
        if ((raw >> map[3]) & 1) {
            btn |= 0x4;
        }
        if ((raw >> map[4]) & 1) {
            btn |= 0x8;
        }
        if ((raw >> map[5]) & 1) {
            btn |= 0x10;
        }
        if ((raw >> map[6]) & 1) {
            btn |= 0x20;
        }
        if ((raw >> map[7]) & 1) {
            btn |= 0x40;
        }
        if ((raw >> map[8]) & 1) {
            btn |= 0x80;
        }
        if ((raw >> map[0]) & 1) {
            btn |= 0x100;
        }
        if ((raw >> map[1]) & 1) {
            btn |= 0x200;
        }
        pad->buttons = btn;
    }
}
