/* Engine torque at the car's current rpm: turbo spool and boost, the rev limiter, then throttle against engine braking. */
#include "gt_phys_math.h"
#include "car_physics.h"

/* A view of CarCfg: torque_curve is the curve engine_build_torque_curve fills, max_rpm its rev limit. */
typedef struct {
    unsigned char before_torque_curve_padding[0x74];
    unsigned char torque_curve[0x8c];
    unsigned short max_rpm;
    unsigned char before_turbine_padding[0x0a];
    short turbine[2];
    int spool_rate[2];
    unsigned char before_has_turbo_padding[0x08];
    short has_turbo;
} EngineCfg;

/* A view of CarPhys: rpm and spool are in rpm, accel and boost_ratio in q12. */
typedef struct {
    unsigned char before_accel_padding[0x12];
    short accel;
    unsigned char between_accel_and_rpm_padding[0x12];
    short rpm;
    unsigned char before_spool_peak_padding[0x08];
    unsigned short spool_peak;
    short f32;
    unsigned char before_cfg_padding[0x160];
    EngineCfg cfg;
    unsigned char after_cfg_padding[0x690 - 0x194 - sizeof(EngineCfg)];
    int f690;
    int f694;
    unsigned char before_boost_padding[0x7a0 - 0x698];
    short boost_ratio;
    short boost;
    short spool[2];
    unsigned char before_rev_cut_padding[0x02];
    unsigned char rev_cut;
} EngineCar;

int engine_calc_boost_clamped();

int car_engine_torque(void *arg)
{
    EngineCar *car = (EngineCar *)arg;
    EngineCfg *cfg = &car->cfg;
    int throttle;

    if (cfg->has_turbo == 0) {
        throttle = car->accel;
    } else {
        int target = FMUL32(car->boost_ratio, car->rpm);
        int i;
        int boost;

        for (i = 0; i < 2; i++) {
            if (cfg->turbine[i] != 0) {
                long long p;
                int d = FMUL(target - car->spool[i], cfg->spool_rate[i]);
                p = (long long)d * (long long)SCRATCH_STEP_TIME;
                if (p < 0) p += 65535;
                d = (int)(p >> 16);
                car->spool[i] += d;
                if ((d > 0 && car->spool[i] > car->rpm) || (d < 0 && car->spool[i] < car->rpm)) {
                    car->spool[i] = car->rpm;
                }
            }
        }

        boost = FMUL32(car->accel, engine_calc_boost_clamped(cfg->torque_curve, car->spool[0], car->spool[1]));
        car->boost = boost;
        throttle = (boost << 12) / engine_calc_boost_clamped(cfg->torque_curve, car->rpm, car->rpm);
        car->boost_ratio = throttle;

        if (car->f32 == 0) {
            if (car->accel < 2048) {
                car->f32 = boost;
                if ((short)boost <= 0) {
                    car->f32 = 1;
                }
            }
        } else if (car->f32 == -1) {
            if (car->accel > 3072) {
                car->f32 = 0;
            }
        } else {
            car->f32 = -1;
        }

        car->spool_peak = car->spool[0];
        if ((int)car->spool_peak < car->spool[1]) {
            car->spool_peak = car->spool[1];
        }
    }

    if (car->rev_cut == 0) {
        if (car->rpm >= cfg->max_rpm) {
            car->rev_cut = 1;
        }
    } else {
        if (car->rpm < cfg->max_rpm - 500) {
            car->rev_cut = 0;
        }
    }

    if (car->rev_cut == 0) {
        return FMUL(throttle, car->f690 + car->f694) - car->f694;
    }
    return -car->f694;
}
