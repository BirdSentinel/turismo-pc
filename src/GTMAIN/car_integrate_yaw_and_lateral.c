/* Integrates a car's yaw rate from the moment of its axles' side forces and
 * sets its lateral acceleration. */
#include "car_physics.h"
#include "gt_phys_math.h"

void car_integrate_yaw_and_lateral(CarPhys *car, int idx)
{
    CarCfg *cfg = &car->cfg;
    int front, rear;

    front = car->lat_force[0] + car->front_cornering_force;
    rear = car->lat_force[1] + car->rear_cornering_force;
    front = FMUL(PHYS_SCRATCH->car[idx].steer_cos, front);
    front += FMUL(PHYS_SCRATCH->car[idx].steer_sin, car->front_drive_force + car->front_resist_force);
    if (car->airborne != 0) {
        car->f788 = 0;
        return;
    }
    car->yaw_vel = FMUL_16(FMUL(FMUL(front, cfg->c0c) - FMUL(rear, cfg->c0e), cfg->c60), SCRATCH_STEP_TIME) + car->yaw_vel;
    if (car->yaw_vel > 4096) {
        car->yaw_vel = 4096;
    } else if (car->yaw_vel < -4096) {
        car->yaw_vel = -4096;
    }
    car->f788 = -front - rear - car->f798;
    car->f788 = FMUL(car->f788, cfg->inv_mass);
}
