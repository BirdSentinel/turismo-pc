/* Advances a car's engine speed through its clutch state and applies the
 * gear car_select_gear chooses. */
#include "car_physics.h"
#include "gt_phys_math.h"

int car_engine_torque(void *car);

void car_update_gearbox(CarPhys *car, int idx)
{
    CarCfg *cfg = &car->cfg;
    int wheel_rpm;
    int gear;
#ifdef VERSION_EU
    int hold_shift = 0;
#endif

    if (car->clutch_state == 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        wheel_rpm = FMUL(car_engine_torque(car), cfg->c490);
        car->engine_speed += FMUL_16(wheel_rpm, SCRATCH_STEP_TIME);
#else
        car->engine_speed += FMUL(FMUL32_16(car_engine_torque(car), SCRATCH_STEP_TIME), cfg->c490);
#endif
        if (car->engine_speed < (cfg->idle_rpm << 12) / 60) {
            car->engine_speed = (cfg->idle_rpm << 12) / 60;
        }
    } else {
        switch (cfg->drivetrain) {
        case 0:
        case 3:
        case 4:
            wheel_rpm = FMUL(cfg->gear_ratio[car->gear], car->axle_fwd_speed[1]);
            break;
        case 1:
        case 2:
            wheel_rpm = FMUL(cfg->gear_ratio[car->gear], car->axle_fwd_speed[0]);
            break;
        default:
            wheel_rpm = 0;
            break;
        }
        if (car->gear == 0) {
            wheel_rpm = -wheel_rpm;
        }
        if (car->clutch_state == 1) {
            car->engine_speed = wheel_rpm;
        } else if (car->clutch_state == 2 || car->clutch_state == 3) {
            if ((PHYS_SCRATCH->car[idx].f3c >= PHYS_SCRATCH->car[idx].f38 && car->engine_speed >= wheel_rpm)
             || (PHYS_SCRATCH->car[idx].f3c <= PHYS_SCRATCH->car[idx].f38 && wheel_rpm >= car->engine_speed)) {
#ifdef VERSION_EU
                hold_shift = 1;
#endif
                car->clutch_state = 1;
                car->engine_speed = wheel_rpm;
            }
        }
        if (car->engine_speed < 0) {
            car->engine_speed = 0;
        } else if (car->engine_speed >= ((cfg->rev_limit + 10) << 12) / 60) {
            car->engine_speed = ((cfg->rev_limit + 10) << 12) / 60;
        }
    }
#ifdef VERSION_EU
    gear = car_select_gear(car, (signed char *)&PHYS_SCRATCH->ctrl[idx], hold_shift);
#else
    gear = car_select_gear(car, (signed char *)&PHYS_SCRATCH->ctrl[idx]);
#endif
    if (gear != -1) {
        if (car->clutch_state != 0) {
            car->clutch_state = 3;
        }
        car->gear = gear;
    }
}
