/* The turbo boost multiplier (q12, 4096 = 1.0), capped at 1.0 plus the curve's boost_limit. */
#include "engine_curve.h"

int engine_calc_turbo_boost(EngineCurve *, short, short);

int engine_calc_boost_clamped(EngineCurve *eng, short rpm0, short rpm1)
{
    int boost = engine_calc_turbo_boost(eng, rpm0, rpm1);
    int limit = eng->boost_limit + 4096;

    if (limit < boost) {
        boost = limit;
    }
    return boost;
}
