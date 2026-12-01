#include "angle_delta.h"
#include "gt_phys_math.h"

int abs(int);
int tire_curve_eval_angle(int, int);

typedef struct {
    unsigned char lead_padding[0x18];
    int f18;
    unsigned char pad1c[6];
    short f22;
    unsigned char before_max_slip_padding[0x0e];
    short f32;
    unsigned char tail_padding[0x10];
} Wheel5BFB0;

typedef struct {
    unsigned char before_tire_curves_padding[0x1c0];
    unsigned char front_tire_curve[0x2c];
    unsigned char f1ec[0x2c];
} Sub5BFB0;

typedef struct {
    unsigned char before_steer_padding[0x0e];
    short f0e;
    unsigned char before_wheels_padding[0x74];
    Wheel5BFB0 wheels[4];
    Sub5BFB0 sub;
    unsigned char pad3ac[0x318];
    int front_fwd_speed;
    int rear_fwd_speed;
    short f6cc;
    short f6ce;
    int front_cornering_force;
    int rear_cornering_force;
    unsigned char before_slip_weight_padding[0x18];
    short front_slip_weight;
    short rear_slip_weight;
} Car5BFB0;

void car_calc_cornering_forces(Car5BFB0 *car)
{
    int slip[4];
    int i;
    int val;
    Sub5BFB0 *sub = &car->sub;

    if (car->front_slip_weight == 0) {
        car->front_cornering_force = 0;
        car->wheels[0].f22 = 0;
        car->wheels[1].f22 = 0;
    } else {
        int ang = car->f6cc;
        if (car->front_fwd_speed > 0) {
            val = FMUL(car->front_slip_weight, tire_curve_eval_angle((int)sub->front_tire_curve, angle_delta(car->f0e, ang)));
            slip[0] = slip[1] = val;
            for (i = 0; i < 2; i++) {
                int max_s = car->wheels[i].f32;
                if (slip[i] > max_s) {
                    slip[i] = max_s;
                } else if (slip[i] < -max_s) {
                    slip[i] = -max_s;
                }
                car->wheels[i].f22 = abs(slip[i]);
                slip[i] = (car->wheels[i].f18 * slip[i]) / 4096;
            }
            car->front_cornering_force = slip[0] + slip[1];
        } else {
            val = FMUL(car->front_slip_weight, tire_curve_eval_angle((int)sub->front_tire_curve, angle_delta(car->f0e + 2048, ang)));
            slip[0] = slip[1] = val;
            for (i = 0; i < 2; i++) {
                int max_s = car->wheels[i].f32;
                if (slip[i] > max_s) {
                    slip[i] = max_s;
                } else if (slip[i] < -max_s) {
                    slip[i] = -max_s;
                }
                car->wheels[i].f22 = abs(slip[i]);
                slip[i] = (car->wheels[i].f18 * slip[i]) / 4096;
            }
            car->front_cornering_force = -(slip[0] + slip[1]);
        }
    }

    if (car->rear_slip_weight == 0) {
        car->rear_cornering_force = 0;
        car->wheels[2].f22 = 0;
        car->wheels[3].f22 = 0;
    } else {
        int ang = car->f6ce;
        if (car->rear_fwd_speed > 0) {
            val = FMUL(car->rear_slip_weight, tire_curve_eval_angle((int)sub->f1ec, angle_delta(0, ang)));
            slip[2] = slip[3] = val;
            for (i = 2; i < 4; i++) {
                int max_s = car->wheels[i].f32;
                if (slip[i] > max_s) {
                    slip[i] = max_s;
                } else if (slip[i] < -max_s) {
                    slip[i] = -max_s;
                }
                car->wheels[i].f22 = abs(slip[i]);
                slip[i] = (car->wheels[i].f18 * slip[i]) / 4096;
            }
            car->rear_cornering_force = slip[2] + slip[3];
        } else {
            val = FMUL(car->rear_slip_weight, tire_curve_eval_angle((int)sub->f1ec, angle_delta(2048, ang)));
            slip[2] = slip[3] = val;
            for (i = 2; i < 4; i++) {
                int max_s = car->wheels[i].f32;
                if (slip[i] > max_s) {
                    slip[i] = max_s;
                } else if (slip[i] < -max_s) {
                    slip[i] = -max_s;
                }
                car->wheels[i].f22 = abs(slip[i]);
                slip[i] = (car->wheels[i].f18 * slip[i]) / 4096;
            }
            car->rear_cornering_force = -(slip[2] + slip[3]);
        }
    }
}

int calc_low_speed_lateral_damping(int a0, int a1)
{
    int v1;
    int f;
    if (a1 > 0) {
        if (a1 < 2276) {
            v1 = (a1 * 14742) / 4096;
        } else {
            v1 = 8192;
        }
    } else if (a1 < 0) {
        if (a1 < -2275) {
            v1 = -8192;
        } else {
            v1 = (a1 * 14742) / 4096;
        }
    } else {
        return 0;
    }
    if (a0 < 0) {
        a0 = -a0;
    }
    a0 = (5690 - a0) * 2948;
    if (a0 < 0) {
        a0 += 4095;
    }
    f = a0 >> 12;
    return (short)((f * v1) / 4096);
}
