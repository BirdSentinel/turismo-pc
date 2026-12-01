/* Resets each wheel's tire temperature, grip and heat. */
#include "car_physics.h"

extern int g_gtmain_tire_temp_max;
extern int g_gtmain_tire_temp_cold_min;
extern unsigned short g_gtmain_tire_cold_grip_loss_q12[];

void car_reset_tires(CarPhys *car)
{
    int i;
    for (i = 0; i < 4; i++) {
        WheelPhys *w = &car->w[i];
        w->f20 = 0;
        w->f22 = 0;
        if (g_gtmain_tire_temp_max != 0) {
            int v = g_gtmain_tire_temp_cold_min;
            w->temperature = v;
            if (v < 0) {
                w->temperature_index = -63;
            } else {
                w->temperature_index = 0;
            }
            w->grip = 4096 - g_gtmain_tire_cold_grip_loss_q12[0];
        } else {
            w->temperature = 0;
            w->temperature_index = 0;
            w->grip = 4096;
        }
        w->heat = 0;
    }
}
