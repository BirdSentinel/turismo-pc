/* Integrates a car's forward speed from the step's longitudinal forces and its scratchpad values. */
#include "car_physics.h"

#define DIV4096(x) ({ int _t = (x); if (_t < 0) _t += 4095; _t >> 12; })
#define MUL_FX12(a, b) ({ long long _p = (long long)(a) * (b); if (_p < 0) _p += 4095; (int)(_p >> 12); })
#define MUL_FX16(a, b) ({ long long _p = (long long)(a) * (b); if (_p < 0) _p += 65535; (int)(_p >> 16); })

void car_integrate_longitudinal(CarPhys *car, int idx)
{
    int steer_cos = PHYS_SCRATCH->car[idx].steer_cos;
    int steer_sin = PHYS_SCRATCH->car[idx].steer_sin;
    int force;

    force = DIV4096(steer_cos * car->front_drive_force) + car->rear_drive_force + car->f79c;
    car->f79c = force;
    force += PHYS_SCRATCH->car[idx].f50;
    car->f79c = force;
    force += car->f794;
    force += car->drag_force;
    car->f784 += MUL_FX12(force, PHYS_SCRATCH->car[idx].f44);
    car->fwd_speed = MUL_FX16(car->f784, PHYS_SCRATCH->step_time) + car->fwd_speed;
    if (car->fwd_speed != 0) {
        int resist = DIV4096(steer_cos * car->front_resist_force) + car->f6ec;
        int resist_accel;
        resist -= DIV4096(steer_sin * (car->front_cornering_force + car->lat_force[0]));
        resist_accel = DIV4096(resist * PHYS_SCRATCH->car[idx].f44);
        {
            int delta = MUL_FX16(resist_accel, PHYS_SCRATCH->step_time);
            register int speed __asm__("$2") = car->fwd_speed;
            int next = delta + speed;
            if ((speed > 0 && next > 0) || (speed < 0 && next < 0)) {
                car->f79c = resist + car->f79c;
                car->f784 = resist_accel + car->f784;
            } else {
                car->f784 += MUL_FX12(-speed, car->dt);
                next = 0;
            }
            car->fwd_speed = next;
        }
    }
}
