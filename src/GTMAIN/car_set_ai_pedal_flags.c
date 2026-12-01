#include "car_physics.h"

void car_set_ai_pedal_flags(CarPhys *car)
{
    int f10;
    int f14;

    f10 = car->throttle_pedal;
    car->f7ae = 0;
    if (f10 != 0) {
        car->f7ae = 0xf;
    }
    f14 = car->f14;
    if (f14 != 0) {
        car->f7ae |= 0xf0;
    }
}
