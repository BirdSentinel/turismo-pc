/* Per-step car readouts: speed in the car's own axes, the speedometer and
 * rpm, wheel spin angles, and the pad's vibration, skid volume and smoke. */
#include "gt_phys_math.h"
#include "car_physics.h"
#include "car_pose.h"

extern short gt_sin_tbl[];
extern short gt_cos_tbl[];
extern int frame_rate;

int dot_long_short(int *, short *);

void car_update_local_velocities(CarSlot *cars, int count)
{
    int i;

    for (i = 0; i < count; i++) {
        CarPhys *car = &cars[i].phys;
        CarCfg *cfg = &car->cfg;
        PhysicsPose *pose = (PhysicsPose *)&car->pos;
        int spin;
        int w;

        car->fwd_speed =
            FMUL((long long)car->vel[0], (long long)pose->v[0].vx) +
            FMUL((long long)car->vel[1], (long long)pose->v[0].vy) +
            FMUL((long long)car->vel[2], (long long)pose->v[0].vz);
        car->side_speed = dot_long_short(car->vel, &pose->v[1].vx);

        if (car->axle_flags[0] == 0) {
            car->axle_fwd_speed[0] = car->fwd_speed;
        }
        if (car->axle_flags[1] == 0) {
            car->axle_fwd_speed[1] = car->fwd_speed;
        }

#if defined(VERSION_US)
        {
            int speed;
            if (car->fwd_speed >= 0) {
                speed = car->fwd_speed;
            } else {
                speed = -car->fwd_speed;
            }
            car->speedometer = FMUL(speed, 9164) >> 12;
        }
#elif defined(VERSION_EU)
        {
            int speed;
            if (car->fwd_speed >= 0) {
                speed = car->fwd_speed;
            } else {
                speed = -car->fwd_speed;
            }
            car->speedometer = FMUL(speed, 14745) >> 12;
        }
#else
        if (car->fwd_speed >= 0) {
            car->speedometer = FMUL(14745, car->fwd_speed) >> 12;
        } else {
            car->speedometer = FMUL(-car->fwd_speed, 14745) >> 12;
        }
#endif

        car->rpm = (car->engine_speed * 60) / 4096;
        if (car->rpm < cfg->idle_rpm) {
            car->rpm = cfg->idle_rpm - 1;
        }

        spin = FMUL_16(PHYS_SCRATCH->step_time, car->axle_fwd_speed[0]);
        spin = FMUL((long long)spin, (long long)cfg->inv_tire_radius[0]);
        spin = FMUL(spin, 652);
        car->w[0].spin_angle += spin;
        car->w[1].spin_angle += spin;

        spin = FMUL_16(PHYS_SCRATCH->step_time, car->axle_fwd_speed[1]);
        spin = FMUL((long long)spin, (long long)cfg->inv_tire_radius[1]);
        spin = FMUL(spin, 652);
        car->w[2].spin_angle += spin;
        car->w[3].spin_angle += spin;

        for (w = 0; w < 4; w++) {
            WheelPhys *wheel = &car->w[w];
            while (wheel->spin_angle >= 4096) {
                wheel->spin_angle -= 4096;
            }
            while (wheel->spin_angle < 0) {
                wheel->spin_angle += 4096;
            }
        }
    }
}

void car_update_feedback(CarPhys *car)
{
    int slow;
    int dust_sum;
    int damper_vib;
    int surface_vib;
    int hit_vib;
    int drive_vib;
    int resist_vib;
    int base_vib;
    int side_speed[4];
    int i;
    int *step_time;
    int vib;
    int speed;

    slow = (car->fwd_speed >= -2275 && car->fwd_speed <= 2275 &&
            car->side_speed >= -2275 && car->side_speed <= 2275);

    dust_sum = 0;
    damper_vib = 0;
    surface_vib = 0;
    hit_vib = 0;

    drive_vib = car->w[0].slip;
    drive_vib = FMUL((drive_vib = FMUL(drive_vib, drive_vib) + 409), car->front_drive_force);
    if (drive_vib < 0) drive_vib = -drive_vib;
    drive_vib = (drive_vib * 2) / 3;
    if (drive_vib > 1365) drive_vib = 1365;

    resist_vib = car->front_resist_force;
    resist_vib /= 12;
    resist_vib = FMUL(resist_vib, resist_vib);
    if (resist_vib > 1365) resist_vib = 1365;
    if (slow != 0) resist_vib = 0;

    base_vib = drive_vib + resist_vib;

    if (car->timer_22 == frame_rate || car->impact_peak < car->impact) {
        car->impact_peak = car->impact;
    } else if (car->timer_22 < (frame_rate * 3) / 5) {
        car->impact_peak = 0;
    }

    if (car->impact_peak != 0) {
        int v = car->impact_peak << 3;
        hit_vib = v + 1024;
    }

    {
        int front = FMUL(gt_cos_tbl[car->steer_angle & 0xfff], car->axle_side_speed[0])
                  + FMUL(gt_sin_tbl[car->steer_angle & 0xfff], car->fwd_speed);
        side_speed[0] = side_speed[1] = front;
        side_speed[2] = side_speed[3] = car->axle_side_speed[1];
    }

    for (i = 0, step_time = &SCRATCH_STEP_TIME; i < 4; i++) {
        WheelPhys *w = &car->w[i];

        if (car->flag_698 == 0) {
            if (w->damper_f > 0) {
                int v = w->damper_f / 12;
                if (v > 4096) v = 4096;
                damper_vib += v;
            }
            if (i < 2 && w->surface == 1) {
                int v = FMUL(w->force_total / 8, car->fwd_speed / 64);
#if defined(VERSION_US) || defined(VERSION_EU)
                if (v < 0) v = -v;
#endif
                if (v > 1024) v = 1024;
                surface_vib += v;
            }
        }

        if (w->grounded == 0) {
            w->skid_volume = 0;
            w->long_slip = 0;
            w->smoke = 0;
        } else {
            int s = (side_speed[i] * 80) / 4096;
            int sq = s * s;
            int lvl;
            s = sq / 4096;
            if (s > 128) s = 128;

            if (w->long_slip == 127) {
                lvl = (slow == 0) ? 192 : 0;
            } else if (w->long_slip > 0) {
                lvl = s + w->long_slip + 48;
                if (lvl > 192) lvl = 192;
                if (slow != 0) lvl = 0;
            } else {
                lvl = s - w->long_slip * 2 + 48;
                if (lvl > 192) lvl = 192;
            }

            switch (w->surface) {
            case 2:
            case 3:
            case 4:
            case 5: {
                int dust;
#if !defined(VERSION_US) && !defined(VERSION_EU)
                w->skid_volume = 0;
#endif
                dust = lvl + w->ripple_amp / 256;
                lvl += 24;
                lvl += dust;
                if (dust < 64) dust = 0;
                dust_sum += dust;
                if (lvl > 255) {
                    lvl = 255;
                } else if (lvl < 96) {
                    lvl = 0;
                }
                w->smoke = lvl;
#if defined(VERSION_US) || defined(VERSION_EU)
                w->skid_volume = 0;
#endif
                break;
            }
            default:
                if (lvl > 255) {
                    lvl = 255;
                } else if (lvl < 96) {
                    lvl = 0;
                }
#if defined(VERSION_US) || defined(VERSION_EU)
                w->smoke = (lvl * 3) / 4;
                w->skid_volume = lvl;
#else
                w->skid_volume = lvl;
                w->smoke = (lvl * 3) / 4;
#endif
                break;
            }
        }

        if (w->smoke != 0) {
            w->smoke_timer += (w->ripple_amp * *step_time) / 65536;
            if (w->smoke_timer >= 34) {
                w->smoke_timer = 0;
            } else {
                w->smoke = 0;
            }
        } else {
            w->smoke_timer = 34;
        }
    }

    vib = damper_vib + surface_vib;
    if (vib < base_vib) vib = base_vib;
    if (vib < hit_vib) vib = hit_vib;
    vib >>= 4;
    if (vib > 255) vib = 255;
    car->vibration_level = vib;
    car->vibration_on = 0;
    if (car->timer_22 > (frame_rate * 4) / 5) {
        car->vibration_on = 1;
    }

    speed = car->fwd_speed;
    if (speed < 0) speed = -speed;
    speed >>= 10;
    dust_sum = (dust_sum * 8) + speed;
    car->travel += (dust_sum * SCRATCH_STEP_TIME) / 65536;
    if (car->travel > 0x7fffffff) {
        car->travel = 0x7fffffff;
    }
}
