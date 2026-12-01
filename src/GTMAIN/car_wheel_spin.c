/* Axle wheel speed: integrates each axle's speed from drive and brake torque
 * and copies the axle slip from the scratchpad into the car's wheels. */
#include "gt_phys_math.h"
#include "car_physics.h"

void car_store_wheel_slip(CarPhys *car, int idx)
{
    int v;
    v = PHYS_SCRATCH->car[idx].axle[0].f18;
    if (v < 0) v = -v;
    car->w[1].f20 = v;
    car->w[0].f20 = v;

    v = PHYS_SCRATCH->car[idx].axle[1].f18;
    if (v < 0) v = -v;
    car->w[3].f20 = v;
    car->w[2].f20 = v;

    v = PHYS_SCRATCH->car[idx].axle[0].f18 / 32;
    if (v < -128) v = -128;
    if (v > 127) v = 127;
    car->w[1].long_slip = v;
    car->w[0].long_slip = v;

    v = PHYS_SCRATCH->car[idx].axle[1].f18 / 32;
    if (v < -128) v = -128;
    if (v > 127) v = 127;
    /* kept: the plain form compiles differently; cause not established */
    {
        signed char r = v;
        __asm__("" : "=r"(r) : "0"(r));
        car->w[3].long_slip = r;
        car->w[2].long_slip = r;
    }
}

void car_integrate_axle_speed(CarPhys *car, int idx, int axle)
{
    CarCfg *cfg = &car->cfg;
    int v;

    if (car->axle_flags[axle] & 8) {
        int gear;
        v = -(PHYS_SCRATCH->car[idx].axle[axle].f0c + PHYS_SCRATCH->car[idx].axle[axle].f10);
        v = FMUL(cfg->tire_radius[axle], v) + PHYS_SCRATCH->car[idx].axle[axle].f04;
        gear = car->gear;
        v = ((long long)v << 12) / cfg->c444[gear];
        v = FMUL(v << 10, cfg->c49c[gear]);
        v = FMUL_16(v, PHYS_SCRATCH->step_time);
        car->axle_fwd_speed[axle] += FMUL(cfg->tire_radius[axle], v);
    } else if (car->axle_flags[axle] & 4) {
        v = -(PHYS_SCRATCH->car[idx].axle[axle].f0c + PHYS_SCRATCH->car[idx].axle[axle].f10);
        v = FMUL(cfg->tire_radius[axle], v) + PHYS_SCRATCH->car[idx].axle[axle].f04;
        v = ((long long)v << 12) / cfg->c444[car->gear];
        v = ((long long)v << 12) / cfg->c498[axle];
        v = FMUL_16(v, PHYS_SCRATCH->step_time);
        car->axle_fwd_speed[axle] += FMUL(cfg->tire_radius[axle], v);
    }

    if (car->axle_flags[axle] & 2) {
        v = PHYS_SCRATCH->car[idx].axle[axle].f08;
        v = ((long long)v << 12) / cfg->c444[car->gear];
        v = ((long long)v << 12) / cfg->c498[axle];
        v = FMUL_16(v, PHYS_SCRATCH->step_time);
        v = FMUL(cfg->tire_radius[axle], v);
        if (car->axle_fwd_speed[axle] > 0) {
            car->axle_fwd_speed[axle] -= v;
            if (car->axle_fwd_speed[axle] < 0) {
                car->axle_fwd_speed[axle] = 0;
            }
        } else if (car->axle_fwd_speed[axle] < 0) {
            car->axle_fwd_speed[axle] += v;
            if (car->axle_fwd_speed[axle] > 0) {
                car->axle_fwd_speed[axle] = 0;
            }
        }
    }
}
