/* Works out each wheel's load for the step: its force through the car's
 * front and rear load curves, scaled by the roll factor and the surface grip. */
#include "car_physics.h"

extern int g_gtmain_tire_temp_max;
extern char g_gtmain_surface_grip_scale_q12[];
int curve_eval_i32();
int curve_table_lookup();

static void car_calc_wheel_loads(CarPhys *car)
{
    CarCfg *cfg;
    short roll;
    int tilt;
    /* [0..3]: each wheel's load; [4..7]: its roll factor */
    int load[8];
    int i, j, k;

    cfg = &car->cfg;
    roll = car->roll;
    tilt = roll - car->f76e;
    load[4] = car->cfg.c41c - tilt;
    if (load[4] < 0) {
        load[4] = -load[4];
    }
    load[5] = cfg->c41c + tilt;
    if (load[5] < 0) {
        load[5] = -load[5];
    }
    load[6] = cfg->c41e - tilt;
    if (load[6] < 0) {
        load[6] = -load[6];
    }
    load[7] = cfg->c41e + tilt;
    if (load[7] < 0) {
        load[7] = -load[7];
    }
    load[4] = (short)curve_table_lookup((char *)cfg + 0x3e0, ((short *)load)[8]);
    load[5] = (short)curve_table_lookup((char *)cfg + 0x3e0, ((short *)load)[10]);
    load[6] = (short)curve_table_lookup((char *)cfg + 0x3fc, ((short *)load)[12]);
    load[7] = (short)curve_table_lookup((char *)cfg + 0x3fc, ((short *)load)[14]);
    load[0] = car->w[0].force_total;
    load[1] = car->w[1].force_total;
    load[2] = car->w[2].force_total;
    load[3] = car->w[3].force_total;
    if (g_gtmain_tire_temp_max != 0 && (car->flags_3a & 0x10) == 0) {
        for (i = 0; i < 4; i++) {
            load[i] = (car->w[i].grip * load[i]) / 4096;
        }
    }
    for (i = 0; i < 4; i++) {
        car->w[i].f1c = load[i];
    }
    load[0] = curve_eval_i32((char *)cfg + 0x388, load[0]);
    load[1] = curve_eval_i32((char *)cfg + 0x388, load[1]);
    load[2] = curve_eval_i32((char *)cfg + 0x3b4, load[2]);
    load[3] = curve_eval_i32((char *)cfg + 0x3b4, load[3]);
    for (j = 0; j < 4; j++) {
        load[j] = load[j] * load[j + 4] / 4096;
    }
    for (k = 0; k < 4; k++) {
        car->w[k].f18 = ((short *)g_gtmain_surface_grip_scale_q12)[car->w[k].surface] * load[k] / 4096;
    }
}

void update_car_wheel_loads(CarSlot *cars, int count)
{
    int i;
    for (i = 0; i < count; i++) {
        car_calc_wheel_loads(&cars[i].phys);
    }
}
