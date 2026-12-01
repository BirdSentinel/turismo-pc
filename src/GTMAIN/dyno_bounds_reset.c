/* Resets the dyno chart's axis maxima to 1. */
#include "dyno_format.h"

void dyno_bounds_reset(struct DynoData *dyno)
{
    dyno->max_rpm = 1;
    dyno->max_power = 1;
    dyno->max_torque = 1;
}
