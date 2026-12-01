/* Computes each tyre's lateral force from its axle's side speed, scaled by
 * wheel slip, surface grip and load, and sums it per axle. */
#include "car_physics.h"
#include "gt_phys_math.h"

extern char g_gtmain_surface_grip_scale_q12[];

int abs(int);
int curve_table_lookup();
int tire_curve_eval_signed();
int calc_low_speed_lateral_damping(int, int);

void car_calc_lateral_forces(CarPhys *car, int idx)
{
    int force[4];
    CarCfg *cfg;
    int steer_cos;
    int steer_sin;
    int speed;
    int axle_speed;
    int side_speed;
    int slip;
    short scale;
    int v;
    int k;

    steer_cos = PHYS_SCRATCH->car[idx].steer_cos;
    speed = car->fwd_speed;
    axle_speed = car->axle_fwd_speed[0];
    cfg = &car->cfg;
    steer_sin = PHYS_SCRATCH->car[idx].steer_sin;
    slip = speed - axle_speed;
    side_speed = FMUL(steer_cos, car->axle_side_speed[0]) + FMUL(steer_sin, speed);

    scale = FMUL(steer_cos, (short)curve_table_lookup(cfg->lat_scale_curve_f, car->w[0].slip));
    v = FMUL32(scale, tire_curve_eval_signed(cfg->lat_curve_f, side_speed));
    force[0] = force[1] = v;

    if (axle_speed >= -5689 && axle_speed <= 5689 && slip >= -1137 && slip <= 1137) {
        force[0] += (short)calc_low_speed_lateral_damping(axle_speed, side_speed);
        force[1] = force[0];
    }

    {
        int r_axle_speed = car->axle_fwd_speed[1];
        int r_slip = car->fwd_speed - r_axle_speed;
        int r_side_speed = car->axle_side_speed[1];
        short r_scale = curve_table_lookup(cfg->lat_scale_curve_r, car->w[2].slip);
        int rv = FMUL32(r_scale, tire_curve_eval_signed(cfg->lat_curve_r, r_side_speed));
        force[2] = force[3] = rv;

        if (r_axle_speed >= -5689 && r_axle_speed <= 5689 && r_slip >= -1137 && r_slip <= 1137) {
            force[2] += (short)calc_low_speed_lateral_damping(r_axle_speed, r_side_speed);
            force[3] = force[2];
        }
    }

    for (k = 0; k < 4; k++) {
        force[k] = (((short *)g_gtmain_surface_grip_scale_q12)[car->w[k].surface] * force[k]) / 4096;
        force[k] = FMUL(car->w[k].f1c, force[k]);
    }

    car->lat_force[0] = force[0] + force[1];
    car->lat_force[1] = force[2] + force[3];

    for (k = 0; k < 4; k++) {
        int sum = car->w[k].f22 + abs(force[k]);
        if (sum > 32767) {
            sum = 32767;
        }
        car->w[k].f22 = sum;
    }
}
