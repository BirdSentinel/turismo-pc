/* Per-axle side speeds from the car's side speed and yaw rate, and each axle's slip angle. */
#include "car_physics.h"

short calc_slip_angle(short *, int, int);

void car_calc_slip_angles(CarPhys *car)
{
    CarCfg *cfg = &car->cfg;
    int yaw_rate = (car->yaw_vel * 25736) / 4096;   /* 25736: 2 pi in 4.12 fixed point */
    car->axle_side_speed[0] = car->side_speed - (yaw_rate * cfg->c0c) / 4096;
    car->axle_side_speed[1] = car->side_speed + (yaw_rate * cfg->c0e) / 4096;
    car->slip_angle[0] = calc_slip_angle(&car->slip_weight[0], car->axle_fwd_speed[0], car->axle_side_speed[0]);
    car->slip_angle[1] = calc_slip_angle(&car->slip_weight[1], car->axle_fwd_speed[1], car->axle_side_speed[1]);
}
