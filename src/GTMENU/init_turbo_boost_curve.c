/* The turbo boost stages from the car spec: each stage's peak rpm, peak boost and
   falloff, all zero when the car has no boost limit or its first stage is incomplete. */
#include "engine_curve.h"

void init_turbo_boost_curve(CarSpec *car, EngineCurve *eng, void *extra)
{
    if (car->boost_limit != 0) {
        __asm__("" : : : "memory");
        eng->boost_limit = (car->boost_limit * 4096) / 10;
        if (car->boost[0].rpm == 0 || car->boost[0].peak == 0 || car->boost[0].spool_rate == 0) {
            eng->boost_limit = 0;
        }
    } else {
        eng->boost_limit = 0;
    }

    if (eng->boost_limit == 0) {
        eng->boost_peak[0] = 0;
        eng->boost_spool_rate[0] = 0;
        eng->boost_falloff[0] = 0;
        eng->boost_rpm[0] = 0;
        eng->boost_peak[1] = 0;
        eng->boost_spool_rate[1] = 0;
        eng->boost_falloff[1] = 0;
        eng->boost_rpm[1] = 0;
        return;
    }

    eng->boost_peak[0] = (car->boost[0].peak * 4096) / 10;
    eng->boost_spool_rate[0] = (car->boost[0].spool_rate * 4096) / 10;
    {
        short rpm = car->boost[0].rpm * 100;
        long long rpm_sq = (long long)rpm * (long long)rpm;
        long long peak = eng->boost_peak[0];
        long long num;
        eng->boost_rpm[0] = rpm;
        __asm__("" : "=r"(peak) : "0"(peak));
        num = peak << 12;
        if (rpm_sq < 0) {
            rpm_sq += 4095;
        }
        eng->boost_falloff[0] = num / (int)(rpm_sq >> 12);
    }

    eng->boost_peak[1] = 0;
    eng->boost_spool_rate[1] = 0;
    eng->boost_rpm[1] = 0;
    eng->boost_falloff[1] = 0;

    if ((car->boost[1].peak + car->boost[1].spool_rate + car->boost[1].rpm) != 0 &&
        car->boost[1].peak != 0 && car->boost[1].rpm != 0 && car->boost[1].spool_rate != 0) {
        short rpm;
        long long rpm_sq;
        long long peak;
        long long num;
        eng->boost_peak[1] = (car->boost[1].peak * 4096) / 10;
        eng->boost_spool_rate[1] = (car->boost[1].spool_rate * 4096) / 10;
        rpm = car->boost[1].rpm * 100;
        rpm_sq = (long long)rpm * (long long)rpm;
        peak = eng->boost_peak[1];
        eng->boost_rpm[1] = rpm;
        __asm__("" : "=r"(peak) : "0"(peak));
        num = peak << 12;
        if (rpm_sq < 0) {
            rpm_sq += 4095;
        }
        eng->boost_falloff[1] = num / (int)(rpm_sq >> 12);
    }
}
