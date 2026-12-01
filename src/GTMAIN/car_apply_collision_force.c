/* Adds the push of a wall hit, along the wall's normal, to a car's force sums. */
#include "car_physics.h"
#include "gt_phys_math.h"

extern int frame_rate;

void car_apply_collision_force(CarPhys *car, int idx)
{
    int steer_sin, steer_cos;
    int lat_f, lat_r;
    int fwd_force, side_force;
    int drive_f;
    int nx, nz;
    int d;
    int s, c;

    if ((car->collision_flags & 1) == 0) {
        return;
    }
    if (car->hit_response == 0) {
        return;
    }
    if (car->flags_3a & 0x10) {
        return;
    }

    steer_cos = PHYS_SCRATCH->car[idx].steer_cos;
    steer_sin = PHYS_SCRATCH->car[idx].steer_sin;
    lat_f = car->lat_force[0];
    lat_r = car->lat_force[1];
    drive_f = car->front_drive_force + car->front_resist_force;

    fwd_force = car->rear_drive_force + car->f6ec;
    fwd_force += FMUL(steer_cos, drive_f);
    fwd_force -= FMUL(steer_sin, lat_f);
    side_force = lat_r + FMUL(steer_cos, lat_f);
    side_force += FMUL(steer_sin, drive_f);

    c = car->hit_nx;
    s = -car->hit_nz;
    nx = FMUL32(car->axis_x[0], c) + FMUL32(car->axis_x[1], s);
    nz = FMUL32(car->axis_y[0], c) + FMUL32(car->axis_y[1], s);

    d = FMUL(nx, fwd_force) - FMUL(nz, side_force) + (car->cfg.total_weight >> 1);
    if (d > 0) {
        int s2, c2;
        register int p __asm__("$3");
        int q, g, h, g2;

        d *= frame_rate;
        d /= 30;
        d *= 8;
        s2 = car->hit_nz;
        c2 = car->hit_nx;
        d = -FMUL((int)car->hit_response << 6, d);

        p = FMUL32(s2, car->axis_x[0]);
        p += FMUL32(c2, car->axis_x[1]);
        q = FMUL32(s2, car->axis_y[0]) + FMUL32(c2, car->axis_y[1]);

        g = FMUL(p, d);
        h = FMUL(q, d);
        g2 = g / 2;
        car->f794 += g2;
        car->f79c += g2;
#if defined(VERSION_US) || defined(VERSION_EU)
        car->f798 -= h;
#else
        car->f798 += h;
#endif
    }
}
