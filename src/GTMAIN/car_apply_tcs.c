#include "car_physics.h"

extern int g_gtmain_tcs_base_scale_q12;
extern int g_gtmain_tcs_slip_gain_q12;

typedef struct {
    char lead_before_slip_padding[0x254];
    short f254;
    char between_tcs_axles_gap[0x294 - 0x256];
    short f294;
} CarSpec;

typedef struct {
    char header_padding[0x12];
    short throttle;
    char after_throttle_padding[0x26 - 0x14];
    short f26;
    char before_wheels_padding[0x84 - 0x28];
    WheelPhys wheels[4];
    CarSpec spec;
    char pad42a[0x5b4 - 0x194 - sizeof(CarSpec)];
    unsigned char traction_mode;
    char after_traction_padding[0x5be - 0x5b5];
    unsigned short f5be;
    char before_tcs_flag_padding[0x69b - 0x5c0];
    unsigned char f69b;
} Car;

void car_apply_tcs(Car *car)
{
    int i;
    int lowest;
    int lower;
    int product;
    int scale;
    int mode;
    CarSpec *spec;

    if (car->f69b != 1)
        return;
    mode = car->traction_mode;
    if (mode == 4)
        return;
    if (mode == 2)
        return;
    if (mode == 3)
        return;
    if (car->f26 < (car->f5be >> 1))
        return;
    if (car->throttle == 0)
        return;

    lowest = 4096;
    spec = &car->spec;
    i = 0;
    do {
        if (car->wheels[i].grounded != 0) {
            int value = car->wheels[i].slip;
            if (value < lowest)
                lowest = value;
        }
    } while (++i < 4);
    if (spec->f254 > spec->f294)
        lower = spec->f294;
    else
        lower = spec->f254;
    product = (lowest - lower) * g_gtmain_tcs_slip_gain_q12;
    if (product < 0)
        product += 4095;
    scale = g_gtmain_tcs_base_scale_q12 + (product >> 12);
    if (scale < 0)
        scale = 0;
    else if (scale > 4096)
        scale = 4096;
    car->throttle = scale * car->throttle / 4096;
}
