/* Chooses a car's next gear: by road speed, engine rpm and driven-wheel spin
 * when the gearbox is automatic, or from the shift input when it is manual. */
#include "car_physics.h"

#ifdef VERSION_EU
static __inline__ int auto_shift(CarPhys *car, signed char *ctrl, int hold_shift)
#else
static __inline__ int auto_shift(CarPhys *car, signed char *ctrl)
#endif
{
    int gear = car->gear;
    CarCfg *cfg = &car->cfg;

    if (ctrl[0] != 0) {
        return -(gear == 0);
    }
    if (car->fwd_speed >= 1139 && car->gear == 0) {
        return 1;
    }
    if (car->throttle != 0 && car->fwd_speed < 1138) {
        if (car->gear == 1) {
            return -1;
        }
        return 1;
    }
    if (gear > 0 && gear < cfg->gear_count) {
        long long revs = (long long)((((int)cfg->rev_limit + 1000) << 12) / 60) << 12;
        int top_speed = revs / (long long)cfg->gear_ratio[gear];
        if (top_speed < car->fwd_speed) {
            return gear + 1;
        }
    }
    if (car->clutch_state != 1) {
        return -1;
    }
#ifdef VERSION_EU
    if (hold_shift != 0) {
        return -1;
    }
#endif
    {
        int up_rpm;
        int down_rpm;
        switch (gear) {
        case 0:
            return -1;
        case 1:
            if (cfg->gear_count == 1) {
                return -1;
            }
            up_rpm = cfg->gear_shift_up[0];
            down_rpm = -0x7fffffff;
            break;
        default:
            up_rpm = (gear < cfg->gear_count) ? cfg->gear_shift_up[gear - 1] : 0x7fffffff;
            down_rpm = cfg->gear_shift_down[gear - 2];
            break;
        }
        if (car->rpm < down_rpm) {
            int next_gear = car->gear - 1;
            if ((car->state == 2 || car->drive_mode != DRIVE_RACE) && car->shift_lock != 0) {
                return -1;
            }
            return next_gear;
        }
        if (up_rpm < car->rpm) {
            int next_gear = car->gear + 1;
            switch (cfg->drivetrain) {
            case DRIVETRAIN_REAR:
            case DRIVETRAIN_4WD_REAR: {
                int peak = cfg->drive_peak_slip_r;
                if (car->w[2].grounded != 0 && peak < car->w[2].slip) {
                    return next_gear;
                }
                if (car->w[3].grounded != 0 && peak < car->w[3].slip) {
                    return next_gear;
                }
                break;
            }
            case DRIVETRAIN_4WD: {
                int peak = cfg->drive_peak_slip_r;
                if (car->w[2].grounded != 0 && peak < car->w[2].slip) {
                    return next_gear;
                }
                if (car->w[3].grounded != 0 && peak < car->w[3].slip) {
                    return next_gear;
                }
            }
            case DRIVETRAIN_FRONT:
            case DRIVETRAIN_4WD_FRONT: {
                int peak = cfg->drive_peak_slip_f;
                if (car->w[0].grounded != 0 && peak < car->w[0].slip) {
                    return next_gear;
                }
                if (car->w[1].grounded != 0 && peak < car->w[1].slip) {
                    return next_gear;
                }
                break;
            }
            }
        }
    }
    return -1;
}

static __inline__ int manual_shift(CarPhys *car, signed char *ctrl)
{
    int gear = car->gear;
    CarCfg *cfg = &car->cfg;

    if (ctrl[0] != 0) {
        return -(gear == 0);
    }
    if (car->gear == 0 && car->throttle_pedal != 0) {
        return 1;
    }
    if (car->shift_lock != 0) {
        car->shift_lock--;
        if (car->shift_lock != 0) {
            return -1;
        }
        if (ctrl[2] != 0) {
            car->shift_lock = 1;
        }
        return -1;
    }
    if (ctrl[2] > 0 && gear < cfg->gear_count) {
        car->shift_lock = 1;
        return car->gear + 1;
    }
    if (ctrl[2] < 0 && gear >= 2) {
        car->shift_lock = 1;
        return car->gear - 1;
    }
    return -1;
}

/* ctrl is the car's control bytes in the scratchpad: [0] asks for reverse
 * (gear 0), [2] is the shift input, positive up and negative down. Returns
 * the gear to select, or -1 to keep the current one. */
#ifdef VERSION_EU
int car_select_gear(CarPhys *car, signed char *ctrl, int hold_shift)
#else
int car_select_gear(CarPhys *car, signed char *ctrl)
#endif
{
    CarCfg *cfg = &car->cfg;
    int mode;

    if (car->timer_0c != 0) {
        if (car->gear == 1) {
            return -1;
        }
        return 1;
    }

    if (car->drive_mode != DRIVE_RACE) {
        mode = 0;
    } else {
        mode = cfg->transmission;
    }
    switch (mode) {
    case 0:
#ifdef VERSION_EU
        return auto_shift(car, ctrl, hold_shift);
#else
        return auto_shift(car, ctrl);
#endif
    case 1:
        return manual_shift(car, ctrl);
    }
    return -1;
}
