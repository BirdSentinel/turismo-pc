/* Builds a car spec's engine, samples its dyno curve into curve and returns
   the curve's peak power. */
#include "dyno_format.h"

void engine_build_torque_curve(void *, void *, int);
void engine_sample_dyno(void *, struct DynoCurve *);

static unsigned short engine_calc_peak_power(void *spec, struct DynoCurve *curve)
{
    char engine[176];

    engine_build_torque_curve(spec, engine, 0);
    engine_sample_dyno(engine, curve);
    return curve->peak_power;
}
