/* Clears each wheel's suspension and ground-contact state. */
#include "car_physics.h"

void car_reset_wheels(CarPhys *car)
{
    int i;
    for (i = 0; i < 4; i++) {
        WheelPhys *w = &car->w[i];
        w->grounded = 1;
        w->smoke = 0;
        w->smoke_timer = 4096;
        w->skid_volume = 0;
        w->long_slip = 0;
        w->spin_angle = 0;
        w->ripple_amp = 0;
        w->slip = 0;
        w->w32 = 0;
        w->ripple_height = 0;
        w->comp_vel = 0;
        w->spring_f = 0;
        w->damper_f = 0;
    }
}
