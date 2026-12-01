/* The torque curve: built from the car's rpm and torque points, then scaled at each
   point by the turbo boost the curve's limit allows. */
#include "engine_curve.h"

int eval_turbo_boost_clamped(EngineCurve *, int, int);
int engine_calc_turbo_boost(EngineCurve *, int, int);

void build_engine_curve(CarSpec *car, EngineCurve *eng, void *extra)
{
    int i;

    eng->min_rpm = car->min_rpm * 10;
    if (car->max_rpm == 0) {
        car->max_rpm = car->curve_rpm[car->curve_points - 1];
    }
    eng->max_rpm = car->max_rpm * 100;
    if (car->curve_torque[car->curve_points - 1] == 0) {
        car->curve_torque[car->curve_points - 1] = car->curve_torque[car->curve_points - 2];
    }

    for (i = 0; i < car->curve_points; i++) {
        eng->xs[i] = ((car->curve_rpm[i] * 100) << 12) / 60;
        eng->ys[i] = (((car->curve_torque[i] * 160564) / 4096) * car->torque_scale) / 10000;
    }

    eng->count = car->curve_points;
    eng->x_ptr = eng->xs;
    eng->extrap_lo = 0;
    eng->extrap_hi = 0;
    eng->y_ptr = eng->ys;

    eng->engine_brake_slope = ((long long)((car->engine_brake_torque * 160564) / 4096) << 12) / eng->xs[car->curve_points - 1];

    init_turbo_boost_curve(car, eng, extra);

    for (i = 0; i < eng->count; i++) {
        short rpm = car->curve_rpm[i] * 100;
        int clamped = eval_turbo_boost_clamped(eng, rpm, rpm);
        int boost = engine_calc_turbo_boost(eng, rpm, rpm);
        int ratio = (clamped << 12) / boost;
        /* kept: indexing eng->ys[i] puts car and eng in each other's saved registers */
        register int off __asm__("$3") = i << 2;
        int *p = (int *)(off + (int)eng);
        long long prod = (long long)ratio * (long long)p[19];
        p += 19;
        if (prod < 0) {
            prod += 4095;
        }
        *p = prod >> 12;
    }
}
