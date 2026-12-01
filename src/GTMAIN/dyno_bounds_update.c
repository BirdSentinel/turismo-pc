/* Widens the dyno chart's axis maxima to take in one more measured curve. */
#include "dyno_format.h"
#include "gear_chart.h"

void dyno_bounds_update(struct DynoData *dyno, GearChart *chart, struct DynoCurve *curve)
{
    unsigned int v;
    v = chart->rpm_hi[chart->num_gears - 1];
    if (dyno->max_rpm < (int)v) {
        dyno->max_rpm = v;
    }
    v = curve->peak_power;
    if (dyno->max_power < (int)v) {
        dyno->max_power = v;
    }
    v = curve->peak_torque;
    if (dyno->max_torque < (int)v) {
        dyno->max_torque = v;
    }
}
