#include "car_physics.h"
#include "gt_phys_math.h"

typedef struct {
    int dt;
} SpadRoot5D;

typedef struct {
    unsigned char lead_padding[0x4e0];
    int tire_load_bias;
    unsigned char before_heat_gains_padding[0x0c];
    short front_lateral_heat_gain;
    short rear_lateral_heat_gain;
    short front_spin_heat_gain;
    short rear_spin_heat_gain;
} CarCfg5D;

typedef struct {
    unsigned char lead_padding[0x38];
    int f38;
    unsigned char pad03c[0x48];
    WheelPhys wheel[4];
    CarCfg5D cfg;
    unsigned char before_state_padding[0x699 - 0x194 - sizeof(CarCfg5D)];
    signed char state_699;
} CarSub5D;

extern int g_gtmain_tire_temp_max;
extern int g_gtmain_tire_hot_grip_loss_q12;
extern int g_gtmain_tire_pit_grip_thresh_q12;
extern int g_gtmain_tire_temp_cold_min;
extern unsigned short g_gtmain_tire_cold_grip_loss_q12[];
extern int g_gtmain_tire_temp_warn_thresh;
extern int g_gtmain_tire_warn_grip_loss_q12;

void car_update_tire_wear(CarSub5D *sub)
{
    CarCfg5D *cfg = &sub->cfg;
    int i;

    for (i = 0; i < 2; i++) {
        WheelPhys *w = &sub->wheel[i];
        w->heat = 0;
        if (w->surface == 0) {
            int load = w->force_total;
            if (load != 0) {
                int heat;
                                load = (load + cfg->tire_load_bias) / 3;
                heat = FMUL32(w->f20, cfg->front_spin_heat_gain) + FMUL32(w->f22, cfg->front_lateral_heat_gain);
                heat = FMUL32_16(FMUL32(heat, load), ((SpadRoot5D *)0x1f800000)->dt);
                w->temperature += heat;
                if (heat >= 256) {
                    heat = 255;
                }
                w->heat = heat;
            }
        }
    }

    for (i = 2; i < 4; i++) {
        WheelPhys *w = &sub->wheel[i];
        w->heat = 0;
        if (w->surface == 0) {
            int load = w->force_total;
            if (load != 0) {
                int heat;
                                load = (load + cfg->tire_load_bias) / 3;
                heat = FMUL32(w->f20, cfg->rear_spin_heat_gain) + FMUL32(w->f22, cfg->rear_lateral_heat_gain);
                heat = FMUL32_16(FMUL32(heat, load), ((SpadRoot5D *)0x1f800000)->dt);
                w->temperature += heat;
                if (heat >= 256) {
                    heat = 255;
                }
                w->heat = heat;
            }
        }
    }

    for (i = 0; i < 4; i++) {
        WheelPhys *w = &sub->wheel[i];
        if (w->temperature >= g_gtmain_tire_temp_max) {
            w->temperature = g_gtmain_tire_temp_max;
            w->grip = 4096 - g_gtmain_tire_hot_grip_loss_q12;
            w->temperature_index = 127;
        } else if (w->temperature >= g_gtmain_tire_temp_warn_thresh) {
            int r = (int)(((long long)(w->temperature - g_gtmain_tire_temp_warn_thresh) << 12) / (g_gtmain_tire_temp_max - g_gtmain_tire_temp_warn_thresh));
            int g = 4096 - FMUL(r, g_gtmain_tire_hot_grip_loss_q12 - g_gtmain_tire_warn_grip_loss_q12);
            w->grip = g - g_gtmain_tire_warn_grip_loss_q12;
            if (r >= 4096) {
                w->temperature_index = 127;
            } else {
                w->temperature_index = (r >> 6) + 64;
            }
        } else if (w->temperature >= 0) {
            int r = (int)(((long long)w->temperature << 12) / g_gtmain_tire_temp_warn_thresh);
            w->grip = 4096 - FMUL(r, g_gtmain_tire_warn_grip_loss_q12);
            if (r >= 4096) {
                w->temperature_index = 63;
            } else {
                w->temperature_index = r >> 6;
            }
        } else if (w->temperature >= g_gtmain_tire_temp_cold_min) {
            int r = (int)(((long long)(-w->temperature) << 12) / (-g_gtmain_tire_temp_cold_min));
            w->grip = 4096 - FMUL(r, *(int *)g_gtmain_tire_cold_grip_loss_q12);
            if (r >= 4096) {
                w->temperature_index = -63;
            } else {
                w->temperature_index = -(r >> 6);
            }
        } else {
            w->grip = 4096;
            w->temperature_index = -128;
        }
    }

    if ((sub->f38 & 0xc0000) == 0) {
        for (i = 0; i < 4; i++) {
            WheelPhys *w = &sub->wheel[i];
            if (w->temperature >= 0 && w->grip < g_gtmain_tire_pit_grip_thresh_q12) {
                unsigned char *f3a = (unsigned char *)&sub->f38 + 2;
                *f3a |= 4;
                if (sub->state_699 != 0) {
                    *f3a |= 8;
                }
                break;
            }
        }
    }
}
