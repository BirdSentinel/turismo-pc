struct WheelSlipCalcState {
    int vel;
    int pad[4];
    signed char dir;
    signed char sign;
    short before_slip_padding;
    short slip;
};
long long __divdi3(long long, long long);

static void calc_wheel_slip_ratio(struct WheelSlipCalcState *a0, int a1, int a2)
{
    a0->vel = a2;
    a0->dir = 0;
    if (a2 >= -568 && a2 <= 568) {
        if (a2 < a1) {
            a0->slip = 4096;
            a0->sign = -1;
        } else if (a1 < a2) {
            a0->slip = 4096;
            a0->sign = 1;
        } else {
            a0->slip = 0;
            a0->sign = 0;
        }
        a0->dir = -1;
    } else if (a2 > 0) {
        if (a2 >= a1) {
            a0->slip = __divdi3((long long)(a1 - a2) << 12, (long long)a2);
            a0->sign = 1;
            a0->dir = 1;
        } else {
            if (a1 >= -568 && a1 <= 568) {
                a0->slip = 0;
            } else {
                a0->slip = __divdi3((long long)(a1 - a2) << 12, (long long)a1);
            }
            a0->sign = -1;
            a0->dir = -1;
        }
    } else {
        if (a1 >= a2) {
            a0->slip = __divdi3((long long)(a1 - a2) << 12, (long long)a2);
            a0->sign = -1;
            a0->dir = 1;
        } else {
            if (a1 >= -568 && a1 <= 568) {
                a0->slip = 0;
            } else {
                a0->slip = __divdi3((long long)(a1 - a2) << 12, (long long)a1);
            }
            a0->sign = 1;
            a0->dir = -1;
        }
    }
    if (a0->slip > 4096) {
        a0->slip = 4096;
    } else if (a0->slip < -4096) {
        a0->slip = -4096;
    }
    if (a0->dir == 0) {
        a0->slip = 0;
    } else {
        int v = (a0->dir > 0) ? a2 : a1;
        if (v < 0) {
            v = -v;
        }
        if (v < 22760) {
            int scale = __divdi3((long long)v << 12, 22760);
            a0->slip = (scale * a0->slip) / 4096;
        }
    }
}

#define FMUL12(a, b) ({ long long _p = (long long)(int)(a) * (long long)(int)(b); if (_p < 0) _p += 4095; (int)(_p >> 12); })
#define FMUL16(a, b) ({ long long _p = (long long)(int)(a) * (long long)(int)(b); if (_p < 0) _p += 65535; (int)(_p >> 16); })

typedef struct {
    unsigned char before_base_inertia_padding[0x28];
    unsigned short f028;
    unsigned char before_drive_type_padding[0x3f6];
    unsigned char drive_type;
    unsigned char after_drive_type_padding[3];
    int vcd_ratio;
    unsigned char after_vcd_ratio_padding[0x1c];
    int gear_ratio[8];
    int gear_inv[8];
    unsigned char after_gear_inv_padding[2];
    short f486;
    short f488;
    unsigned char before_clutch_k_padding[6];
    int clutch_k;
    short clutch_t3;
    short clutch_t2;
    unsigned char before_inertia_padding[0x24];
    short inertia_f;
    short inertia_r;
    int brake_f;
    int brake_r;
    int handbrake_r;
} DrivetrainCarSpec;

typedef struct {
    unsigned char before_throttle_padding[0x12];
    short f012;
    unsigned char before_brake_input_padding[2];
    short f016;
    short f018;
    unsigned char before_gear_padding[6];
    unsigned char gear;
    unsigned char after_gear_padding[0x77];
    int wheel_fl;
    unsigned char after_wheel_fl_padding[0x40];
    int wheel_fr;
    unsigned char after_wheel_fr_padding[0x40];
    int wheel_rl;
    unsigned char after_wheel_rl_padding[0x40];
    int wheel_rr;
    unsigned char after_wheel_rr_padding[0x2c];
    DrivetrainCarSpec spec;
    unsigned char after_spec_padding[0x69b - 0x194 - sizeof(DrivetrainCarSpec)];
    unsigned char clutch;
    short handbrake;
    unsigned char after_handbrake_padding[0x1e];
    int f6bc;
    int side_speed;
    int speed_f;
    int speed_r;
    unsigned char after_axle_speeds_padding[0x2c];
    unsigned char flag_f;
    unsigned char flag_r;
    unsigned char after_axle_flags_padding[0x66];
    int engine_rpm;
    unsigned char after_engine_rpm_padding[0x24];
    int f788;
} DrivetrainCarState;

typedef struct {
    int front_drive;
    int front_brake;
    int after_front_axle_padding[5];
    int rear_drive;
    int rear_brake;
    int after_rear_axle_padding[4];
    int rpm_copy;
    int gear_rpm;
    int before_inv_inertia_padding;
    int inv_inertia;
    int tail_padding[4];
} DrivetrainScratchCar;

typedef struct {
    unsigned char f00;
    signed char f01;
    unsigned char f02;
    unsigned char f03;
} DrivetrainScratchInput;

typedef struct {
    int dt;
    int after_dt_padding;
    DrivetrainScratchCar cars[6];
} DrivetrainScratchRoot;

#define SPAD ((DrivetrainScratchRoot *)0x1f800000)
#define SPAD_IN ((DrivetrainScratchInput *)0x1f8001fc)

int car_engine_torque(void *);

void car_calc_drivetrain(DrivetrainCarState *car, int idx)
{
    DrivetrainCarSpec *spec;
    int vcd_torque;
    int torque;
    int inertia;

    SPAD->cars[idx].gear_rpm = 0;
    SPAD->cars[idx].rpm_copy = 0;
    spec = &car->spec;

    switch (car->clutch) {
        case 0:
            if (SPAD_IN[idx].f01 == 1) {
#if defined(VERSION_US) || defined(VERSION_EU)
                if (car->f6bc < -11380 || car->f6bc > 11380) {
                    car->clutch = 3;
                } else {
                    car->clutch = 2;
                }
#else
                car->clutch = 2;
#endif
            }
            break;
        case 1:
            if (SPAD_IN[idx].f01 == 0) {
                car->clutch = 0;
            }
            break;
    }

    SPAD->cars[idx].front_brake = ({ int _t = car->f016 * spec->brake_f; if (_t < 0) _t += 4095; _t >> 12; });
    SPAD->cars[idx].rear_brake = ({ int _t = car->f018 * spec->brake_r; if (_t < 0) _t += 4095; _t >> 12; }) + ({ int _t = car->handbrake * spec->handbrake_r; if (_t < 0) _t += 4095; _t >> 12; });

    if (car->clutch == 0) {
        SPAD->cars[idx].front_drive = 0;
        SPAD->cars[idx].rear_drive = 0;
        car->flag_f = 0;
        car->flag_r = 0;
    } else {
        if (spec->drive_type == 2) {
            int k = ({ int _t = spec->f486 * spec->f488; if (_t < 0) _t += 4095; _t >> 12; });
            vcd_torque = FMUL12(FMUL12(k, car->speed_f) - car->speed_r, spec->vcd_ratio);
        } else {
            vcd_torque = 0;
        }

        switch (spec->drive_type) {
            case 0:
            case 4:
                car->flag_f = 0;
                car->flag_r = 8;
                break;
            case 1:
                car->flag_f = 8;
                car->flag_r = 0;
                break;
            case 2:
                car->flag_f = 8;
                car->flag_r = 4;
                break;
            case 3:
                car->flag_f = 4;
                car->flag_r = 8;
                break;
        }

        if (car->clutch == 1) {
            torque = ({ int _t = car_engine_torque(car) * spec->gear_ratio[car->gear]; if (_t < 0) _t += 4095; _t >> 12; });
            if (car->gear == 0) {
                torque = -torque;
            }
            switch (spec->drive_type) {
                case 1:
                    SPAD->cars[idx].front_drive = torque;
                    SPAD->cars[idx].rear_drive = 0;
                    break;
                case 2:
                    SPAD->cars[idx].front_drive = torque - vcd_torque;
                    SPAD->cars[idx].rear_drive = vcd_torque;
                    break;
                case 0:
                    SPAD->cars[idx].front_drive = 0;
                    SPAD->cars[idx].rear_drive = torque;
                    break;
                case 3:
                    SPAD->cars[idx].front_drive = FMUL12(torque, spec->vcd_ratio);
                    SPAD->cars[idx].rear_drive = torque - SPAD->cars[idx].front_drive;
                    break;
                case 4: {
                    int diff = car->speed_r - car->speed_f;
                    int sr = car->speed_r;
                    int lat;
                    if (sr < 0) {
                        diff = -diff;
                        sr = -sr;
                    }
                    if (diff > 0) {
                        if (sr >= 45520) {
                            sr = 4096;
                        } else {
                            sr = (sr << 12) / 45520;
                        }
                        diff = FMUL12(sr, diff) / 16;
                        if (diff > 2048) {
                            diff = 2048;
                        }
                        lat = car->f788;
                        if (lat < 0) {
                            lat = -lat;
                        }
                        if (lat > 0) {
                            SPAD->cars[idx].front_drive = FMUL12(diff, torque);
                            SPAD->cars[idx].rear_drive = torque - SPAD->cars[idx].front_drive;
                            car->flag_f = 4;
                        } else {
                            SPAD->cars[idx].front_drive = FMUL12(diff, torque);
                            SPAD->cars[idx].rear_drive = torque - SPAD->cars[idx].front_drive;
                            car->flag_f = 4;
                        }
                    } else {
                        SPAD->cars[idx].front_drive = 0;
                        SPAD->cars[idx].rear_drive = torque;
                    }
                    break;
                }
            }
        } else if (car->clutch == 2 || car->clutch == 3) {
            int eng_t;
            int cl_t;

            SPAD->cars[idx].rpm_copy = car->engine_rpm;

            switch (spec->drive_type) {
                case 0:
                case 3:
                case 4:
                    SPAD->cars[idx].gear_rpm = FMUL12(spec->gear_inv[car->gear], car->speed_r);
                    break;
                case 1:
                case 2:
                    SPAD->cars[idx].gear_rpm = FMUL12(spec->gear_inv[car->gear], car->speed_f);
                    break;
            }

            if (car->gear == 0) {
                SPAD->cars[idx].gear_rpm = -SPAD->cars[idx].gear_rpm;
            }

            if (car->clutch == 3) {
                if (SPAD->cars[idx].rpm_copy > SPAD->cars[idx].gear_rpm) {
                    car->f012 = 0;
                } else {
                    car->f012 = 4096;
                }
            }

            eng_t = car_engine_torque(car);
            if (car->clutch == 3) {
                cl_t = spec->clutch_t3;
            } else {
                cl_t = spec->clutch_t2;
            }

            if (SPAD->cars[idx].rpm_copy < SPAD->cars[idx].gear_rpm) {
                cl_t = -cl_t;
            }

            car->engine_rpm += FMUL16(SPAD->dt, FMUL12(eng_t - cl_t, spec->clutch_k));

            if (car->gear == 0) {
                cl_t = -cl_t;
            }
            torque = FMUL12(cl_t, spec->gear_ratio[car->gear]);

            switch (spec->drive_type) {
                case 1:
                    SPAD->cars[idx].front_drive = torque;
                    SPAD->cars[idx].rear_drive = 0;
                    break;
                case 2:
                    SPAD->cars[idx].front_drive = torque - vcd_torque;
                    SPAD->cars[idx].rear_drive = vcd_torque;
                    break;
                case 0:
                case 4:
                    SPAD->cars[idx].front_drive = 0;
                    SPAD->cars[idx].rear_drive = torque;
                    break;
                case 3:
                    SPAD->cars[idx].front_drive = FMUL12(torque, spec->vcd_ratio);
                    SPAD->cars[idx].rear_drive = torque - SPAD->cars[idx].front_drive;
                    break;
            }
        }
    }

    if (SPAD->cars[idx].front_brake != 0) {
        car->flag_f |= 2;
    }
    if (SPAD->cars[idx].rear_brake != 0) {
        car->flag_r |= 2;
    }
    if (car->wheel_fl == 0 && car->wheel_fr == 0) {
        car->flag_f |= 1;
    }
    if (car->wheel_rl == 0 && car->wheel_rr == 0) {
        car->flag_r |= 1;
    }

    inertia = spec->f028;
    if ((car->flag_f & 1) == 0) {
        int a;
        if (car->flag_f & 0xc) {
            a = 0;
        } else {
            a = spec->inertia_f;
        }
        inertia += a;
    }
    if ((car->flag_r & 1) == 0) {
        int a;
        if (car->flag_r & 0xc) {
            a = 0;
        } else {
            a = spec->inertia_r;
        }
        inertia += a;
    }
    SPAD->cars[idx].inv_inertia = 0x1000000 / (short)inertia;
}

#include "gt_phys_math.h"

typedef struct {
    int f00;
    int drive;
    int brake;
    int f0c;
    int f10;
    signed char f14;
    signed char f15;
    short before_slip_padding;
    short f18;
    short f1a;
} SpadAxle5A0;

typedef struct {
    SpadAxle5A0 axle[2];
    int rpm_copy;
    int gear_rpm;
    short sin_hdg;
    short cos_hdg;
    int inv_inertia;
    int saved_speed;
    int f50;
    int drag;
} SpadCar5A0;

typedef struct {
    int dt;
    SpadCar5A0 cars[6];
} SpadRoot5A0;

typedef struct {
    unsigned char before_load_padding[0x18];
    int load;
    unsigned char pad1c[0x14];
    short f30;
    unsigned char tail_padding[0x44 - 0x32];
} Wheel5A0;

typedef struct {
    unsigned char before_wheels_padding[0x84];
    Wheel5A0 wheel[4];
    unsigned char after_wheels_padding[0x3ac - 0x194];
    unsigned char curve_f[0x40];
    unsigned char curve_r[0x40];
    unsigned char pad42c[0x6c4 - 0x42c];
    int axle_speed[2];
    unsigned char pad6cc[0x6e0 - 0x6cc];
    int front_drive_force;
    int rear_drive_force;
    int front_brake_force;
    int f6ec;
} CarSub5A0;

static void calc_wheel_slip_ratio();
int curve_table_lookup();

void car_calc_longitudinal_forces(CarSub5A0 *sub, int car_idx)
{
    ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].f50 = ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].saved_speed;
    calc_wheel_slip_ratio(&((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0], ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].saved_speed, sub->axle_speed[0]);
    calc_wheel_slip_ratio(&((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1], ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].saved_speed, sub->axle_speed[1]);

    sub->wheel[0].f30 = sub->wheel[1].f30 = ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].f18;
    sub->wheel[2].f30 = sub->wheel[3].f30 = ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].f18;

    ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].f1a = curve_table_lookup(sub->curve_f, ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].f18);
    ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].f1a = curve_table_lookup(sub->curve_r, ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].f18);

    if (((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].f14 > 0) {
        ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].f0c = FMUL((long long)((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].f1a,
            (long long)(sub->wheel[0].load + sub->wheel[1].load));
        if (((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].f15 == -1) {
            ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].f0c = -((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].f0c;
        }
        ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].f10 = 0;
    } else {
        ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].f0c = 0;
        ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].f10 = FMUL((long long)((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].f1a,
            (long long)(sub->wheel[0].load + sub->wheel[1].load));
        if (((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].f15 == -1) {
            ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].f10 = -((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].f10;
        }
    }

    if (((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].f14 > 0) {
        ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].f0c = FMUL((long long)((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].f1a,
            (long long)(sub->wheel[2].load + sub->wheel[3].load));
        if (((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].f15 == -1) {
            ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].f0c = -((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].f0c;
        }
        ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].f10 = 0;
    } else {
        ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].f0c = 0;
        ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].f10 = FMUL((long long)((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].f1a,
            (long long)(sub->wheel[2].load + sub->wheel[3].load));
        if (((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].f15 == -1) {
            ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].f10 = -((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].f10;
        }
    }

    sub->front_drive_force = ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].f0c;
    sub->rear_drive_force = ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].f0c;
    sub->front_brake_force = ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[0].f10;
    sub->f6ec = ((SpadRoot5A0 *)0x1f800000)->cars[car_idx].axle[1].f10;
}
