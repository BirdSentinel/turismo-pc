#include "car_physics.h"

extern int g_gtmain_abs_front_base_scale_q12;
extern int g_gtmain_abs_rear_base_scale_q12;

typedef struct {
    char lead_before_slip_padding[0x256];
    short f256;
    char between_abs_axles_gap[0x296 - 0x258];
    short f296;
    char before_abs_gains_gap[0x4d0 - 0x298];
    int abs_front_slip_gain;
    int abs_rear_slip_gain;
} CarSpec;

typedef struct {
    char header_padding[0x16];
    short brake_f;
    short brake_r;
    char pad01a[0x84 - 0x1a];
    WheelPhys wheels[4];
    CarSpec spec;
} Car;

void car_apply_abs(Car *car)
{
    if (car->brake_f != 0) {
        int best = -4096;
        CarSpec *spec = &car->spec;
        int i;
        int scale;
        for (i = 0; i < 2; i++) {
            if (car->wheels[i].grounded != 0) {
                int value = car->wheels[i].slip;
                if (value > best) {
                    best = value;
                }
            }
        }
        scale = g_gtmain_abs_front_base_scale_q12 - ((best - spec->f256) * spec->abs_front_slip_gain) / 4096;
        if (scale < 0) {
            scale = 0;
        } else if (scale > 4096) {
            scale = 4096;
        }
        car->brake_f = (scale * car->brake_f) / 4096;
    }
    if (car->brake_r != 0) {
        int best = -4096;
        CarSpec *spec = &car->spec;
        int i;
        int scale;
        for (i = 2; i < 4; i++) {
            if (car->wheels[i].grounded != 0) {
                int value = car->wheels[i].slip;
                if (value > best) {
                    best = value;
                }
            }
        }
        scale = g_gtmain_abs_rear_base_scale_q12 - ((best - spec->f296) * spec->abs_rear_slip_gain) / 4096;
        if (scale < 0) {
            scale = 0;
        } else if (scale > 4096) {
            scale = 4096;
        }
        car->brake_r = (scale * car->brake_r) / 4096;
    }
}
