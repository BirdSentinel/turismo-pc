/* Finds the slip angle, from -45 to 45 degrees, at which a configuration's
 * tyre curve gives the most force along the wheel. */
#include "car_physics.h"
#include "gt_phys_math.h"

extern short gt_sin_tbl[];
extern short gt_cos_tbl[];
int tire_curve_eval_angle(int, int);

int car_find_peak_slip_angle(CarCfg *cfg)
{
    int ofs;
    int max;
    int best;
    int deg;
    int angle;
    int force;

    ofs = 0;
    max = 0;
    best = 90;
    for (deg = -45; deg < 46; deg++) {
        angle = (deg << 12) / 360;
        force = tire_curve_eval_angle((int)cfg->slip_angle_curves, angle - ofs);
        force = FMUL(gt_cos_tbl[angle & 0xfff], force);
        if (max < force) {
            max = force;
            best = deg;
        }
    }
    return (best << 12) / 360;
}
