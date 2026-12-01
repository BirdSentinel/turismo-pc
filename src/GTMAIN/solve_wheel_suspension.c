/* Wheel travel, spring and damper forces. */
#include "car_physics.h"
#include "gt_phys_math.h"

int solve_wheel_suspension(CarPhys *car, WheelPhys *wheel, int comp,
                          SuspSpec *spec, int *air_count)
{
    int clamped;
    int vel;
    int spring;
    int damper;
    int sum;
    int tot;

    if (spec->max_comp < comp) {
        int pre;
        wheel->comp = spec->max_comp;
        wheel->grounded = 0;
        (*air_count)++;
        wheel->force_total = 0;
        pre = spec->preload;
        wheel->damper_f = 0;
        wheel->spring_f = -pre;
        return -spec->preload;
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    wheel->grounded = 1;
#endif
    if (comp < spec->min_comp) {
        clamped = spec->min_comp;
    } else {
        clamped = comp;
    }
#if !defined(VERSION_US) && !defined(VERSION_EU)
    wheel->grounded = 1;
#endif
    vel = FMUL(comp - wheel->comp, car->inv_dt);
    wheel->comp_vel = vel;
    spring = -((clamped * spec->k_spring) / 4096);
    if (clamped < 0) {
        int sq = (clamped * clamped) / 4096;
        spring += FMUL(sq, spec->k_bump);
    }
    if (vel >= spec->d_pos_speed2) {
        damper = -spec->d_pos_force2;
    } else {
        /* kept: the plain form compiles differently; cause not established */
        register int kp __asm__("$3") = spec->d_pos_speed1;
        if (vel > kp) {
            int d = vel - kp;
            damper = -spec->d_pos_force1 - (d * spec->d_pos_slope2) / 4096;
        } else if (vel > 0) {
            damper = -((vel * spec->d_pos_slope1) / 4096);
        } else if (vel <= -spec->d_neg_speed2) {
            damper = spec->d_neg_force2;
        } else {
            int kn = spec->d_neg_speed1;
            if (vel < -kn) {
                register int d __asm__("$4") = vel + kn;
                register int q __asm__("$4") = d * spec->d_neg_slope2;
                if (q < 0) q += 4095;
                {
                    register int t __asm__("$2") = q >> 12;
                    damper = spec->d_neg_force1 - t;
                }
            } else if (vel < 0) {
                damper = -((vel * spec->d_neg_slope1) / 4096);
            } else {
                damper = 0;
            }
        }
    }
    wheel->spring_f = spring;
    wheel->comp = clamped;
    wheel->damper_f = damper;
    sum = wheel->spring_f + damper;
    tot = sum + spec->preload;
    wheel->force_total = tot;
    if (tot < 0) {
        wheel->force_total = 0;
    }
    return sum;
}
