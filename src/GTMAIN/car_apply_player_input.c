struct CarInputCfgView {
    unsigned char lead_padding[0x36];
    short f36;
    unsigned char f38[0x24];
    short f5c;
    unsigned char pad5e[0xa4];
    unsigned short f102;
    unsigned char before_drive_flag_padding[0x31f];
    unsigned char f423;
    unsigned char before_clutch_rpm_padding[4];
    unsigned short f428;
};

struct CarInputPhysState {
    unsigned char lead_padding[0x0c];
    unsigned short f0c;
    short f0e;
    short f10;
    unsigned short f12;
    short f14;
    unsigned short f16;
    unsigned short f18;
    short f1a;
    unsigned char pad1c[8];
    short f24;
    short f26;
    unsigned char before_steer_limits_padding[0x0c];
    short f34;
    short f36;
    unsigned char before_cfg_padding[0x15c];
    struct CarInputCfgView sub;
    unsigned char pad5be[0xda];
    unsigned char f698;
    unsigned char before_clutch_padding[2];
    unsigned char f69b;
    short f69c;
    unsigned char pad69e[2];
    unsigned char drive_mode;
    unsigned char before_fwd_speed_padding[0x1b];
    int f6bc;
    unsigned char before_slip_angle_padding[0x0c];
    short f6cc;
};

struct CarControllerInput {
    unsigned short flags;
    short steer;
    short brake;
    short accel;
    unsigned char f8;
    signed char f9;
    signed char fa;
};

extern int g_gtmain_steer_spring_gain_q12;
extern int g_gtmain_steer_damper_gain_q12;
extern int g_gtmain_steer_return_gain_q12;
static short k_gtmain_analog_steer_curve_xs[10] = { 0x0000, 0x0200, 0x0400, 0x0600, 0x0800, 0x0a00, 0x0c00, 0x0e00, 0x1000, 0 };
static short k_gtmain_analog_steer_curve_ys[10] = { 0x0000, 0x06b8, 0x0a28, 0x0c58, 0x0db6, 0x0e92, 0x0f28, 0x0f8c, 0x1000, 0 };
struct SteerResponseCurve { int count; short *x; short *y; };
static struct SteerResponseCurve k_gtmain_analog_steer_curve = { 9, k_gtmain_analog_steer_curve_xs, k_gtmain_analog_steer_curve_ys };
short g_gtmain_throttle_rise_rate[2] = { 4096, 4096 };
short g_gtmain_throttle_fall_rate[2] = { 4096, 4096 };
short g_gtmain_brake_rise_rate[2] = { 1024, 1024 };
short g_gtmain_brake_fall_rate[2] = { 4096, 4096 };
short g_gtmain_handbrake_rise_rate[2] = { 4096, 4096 };
short g_gtmain_handbrake_fall_rate[2] = { 4096, 4096 };

int curve_table_lookup();

#define PAD ((struct CarControllerInput *)a1)
#define OUT ((unsigned char *)a2)

void car_apply_player_input(struct CarInputPhysState *a0, int a1, int *a2, int a3)
{
    struct CarInputCfgView *sub;
    short s1;
    int spd;
    short max_steer;
    short lim;

    spd = 0;
    s1 = a0->f6cc;
    sub = &a0->sub;

    if (a0->f6bc > 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        int t = a0->f6bc * 461;
        if (t < 0) t += 4095;
        spd = t >> 12;
#else
        spd = a0->f24 << 7;
#endif
        if (spd > 32767) {
            spd = 32767;
        }
    }

    max_steer = ((short (*)(void *, short))curve_table_lookup)(sub->f38, (short)spd);
    lim = sub->f5c;
    if (max_steer < lim) {
        lim = max_steer;
    }

    if (a0->f6bc <= 0x855b || (-lim <= s1 && lim >= s1)) {
        a0->f36 = max_steer;
        a0->f34 = -max_steer;
    } else if (s1 > 0) {
        a0->f36 = s1;
        if (a0->f36 > sub->f36) {
            a0->f36 = sub->f36;
        }
        a0->f34 = -max_steer;
    } else if (s1 < 0) {
        a0->f36 = max_steer;
        a0->f34 = s1;
        if (a0->f34 < -sub->f36) {
            a0->f34 = -sub->f36;
        }
    }

    if ((PAD->flags & 1) == 0) {
        short target;
        int acc;
        int next_steer;

        if (PAD->steer > 0) {
            target = a0->f36;
        } else if (PAD->steer < 0) {
            target = a0->f34;
        } else {
            target = 0;
        }

        {
            int t1 = (target - a0->f0e) * g_gtmain_steer_spring_gain_q12;
            int t2;
            if (t1 < 0) t1 += 4095;
            t1 >>= 12;
            t2 = a0->f1a * g_gtmain_steer_damper_gain_q12;
            if (t2 < 0) t2 += 4095;
            acc = t1 - (t2 >> 12);
        }
        if (target == 0) {
            int t3 = a0->f0e * g_gtmain_steer_return_gain_q12;
            if (t3 < 0) t3 += 4095;
            acc -= t3 >> 12;
        }
        {
            int d1 = acc * *(volatile int *)0x1f800000;
            int d2, prev;
            if (d1 < 0) d1 += 65535;
            a0->f1a += d1 >> 16;
            d2 = a0->f1a * *(volatile int *)0x1f800000;
            prev = a0->f0e;
            if (d2 < 0) d2 += 65535;
            next_steer = prev + (d2 >> 16);
        }
        if ((target > 0 && target < next_steer) || (target < 0 && next_steer < target) ||
            (a0->f0e < target && next_steer >= target) || (a0->f0e > target && next_steer <= target)) {
            a0->f0e = target;
            a0->f1a = 0;
        } else {
            a0->f0e = next_steer;
        }
    } else {
        int st;
        if (PAD->flags & 8) {
            st = PAD->steer;
            if (st < 0) {
                st = -st;
            }
            st = (short)curve_table_lookup(&k_gtmain_analog_steer_curve, (short)st);
            if (PAD->steer < 0) {
                st = -st;
            }
        } else {
            st = PAD->steer * PAD->steer;
            if (st < 0) st += 4095;
            st >>= 12;
            if (PAD->steer < 0) {
                st = -st;
            }
        }
        if (st >= 0) {
            int r = a0->f36 * st;
            if (r < 0) r += 4095;
            a0->f0e = r >> 12;
        } else {
            int r = a0->f34 * -st;
            if (r < 0) r += 4095;
            a0->f0e = r >> 12;
        }
    }

    if ((PAD->flags & 2) == 0) {
        if (PAD->f9 != 0 && a0->f0c == 0) {
            OUT[0] = 1;
            a0->f10 += g_gtmain_throttle_rise_rate[a3];
            if (a0->f10 > 4096) {
                a0->f10 = 4096;
            }
        } else {
            OUT[0] = 0;
            if (PAD->accel != 0) {
                a0->f10 += g_gtmain_throttle_rise_rate[a3];
                if (a0->f10 > 4096) {
                    a0->f10 = 4096;
                }
            } else {
                a0->f10 -= g_gtmain_throttle_fall_rate[a3];
                if (a0->f10 < 0) {
                    a0->f10 = 0;
                }
            }
        }
    } else {
        if (PAD->f9 != 0) {
            OUT[0] = 1;
            a0->f10 = 4096;
        } else {
            OUT[0] = 0;
            a0->f10 = PAD->accel;
        }
        if (a0->f10 != 0) {
            a0->f10 = (a0->f10 * 3584) / 4096 + 512;
        }
    }

    if ((PAD->flags & 4) == 0) {
        if (PAD->brake != 0) {
            a0->f14 += g_gtmain_brake_rise_rate[a3];
            if (a0->f14 > 4096) {
                a0->f14 = 4096;
            }
        } else {
            a0->f14 -= g_gtmain_brake_fall_rate[a3];
            if (a0->f14 < 0) {
                a0->f14 = 0;
            }
        }
    } else {
        a0->f14 = PAD->brake;
        if (a0->f14 != 0) {
            a0->f14 = (a0->f14 * 3584) / 4096 + 512;
        }
    }

    if (a0->f0c == 0) {
        OUT[2] = PAD->f8;
    } else {
        OUT[2] = 0;
    }

    if (PAD->fa != 0) {
        a0->f69c += g_gtmain_handbrake_rise_rate[a3];
        if (a0->f69c > 4096) {
            a0->f69c = 4096;
        }
    } else {
        a0->f69c -= g_gtmain_handbrake_fall_rate[a3];
        if (a0->f69c < 0) {
            a0->f69c = 0;
        }
    }

    if (a0->f698 == 0 && a0->f0c == 0 && a0->drive_mode != 7 && (sub->f423 != 1 || a0->f69c != 4096)) {
        if (a0->f69b == 0) {
            OUT[1] = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
            if (a0->f14 != 4096 && (a0->f26 > sub->f428 || a0->f6bc < -11380 || a0->f6bc > 11380)) {
                OUT[1] = 1;
            }
#else
            if (a0->f14 != 4096 && a0->f26 > sub->f428) {
                OUT[1] = 1;
            }
#endif
        } else {
            OUT[1] = 1;
            if (a0->f26 < sub->f102) {
                OUT[1] = 0;
            }
        }
    } else {
        OUT[1] = 0;
    }
}

#undef PAD
#undef OUT
