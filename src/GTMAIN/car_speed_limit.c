/* A car's top speed: the gearing's limit at the rev limit and, when asked, the highest speed at
   which the drive force still beats rolling and aerodynamic drag. */
#include "car_physics.h"
#include "gt_phys_math.h"

struct DragCurve;
extern struct DragCurve g_gtmain_aero_drag_curve;
extern int g_gtmain_surface_drag_scale_q12[8];
int curve_eval_i32();

/* Speeds are m/s in q12: 14745 is 3.6 (to km/h) and 1138 its inverse; 25736 is 2 pi. */
static void car_calc_top_speed(CarCfg *cfg)
{
    int kmh_limit, gear, kmh;
    int revs, rpm, torque, force, speed, drag, downforce_f, downforce_r;

    kmh_limit = FMUL(cfg->top_speed, 14745) >> 12;
    gear = 1;
    for (kmh = 0; kmh < kmh_limit; kmh++) {
        revs = FMUL(kmh * 1138, cfg->gear_ratio[gear]);
        rpm = FMUL32(revs, 60);
        torque = curve_eval_i32(&cfg->torque_curve, revs);
        force = FMUL(torque, FMUL(cfg->gear_ratio[gear], 25736));
        speed = kmh * 1138;
        calc_downforce(cfg, speed, &downforce_f, &downforce_r);
        drag = FMUL(curve_eval_i32(&g_gtmain_aero_drag_curve, speed), g_gtmain_surface_drag_scale_q12[0]);
        drag = FMUL(cfg->total_weight + downforce_f + downforce_r, drag);
        drag -= calc_drag(cfg, speed);
        if (drag < force)
            cfg->top_speed = speed;
        if (gear < cfg->gear_count && cfg->gear_shift_up[gear - 1] < rpm)
            gear++;
    }
}

void car_init_speed_limit(CarCfg *cfg, int update)
{
    int x;
    int d;

    cfg->top_speed = ((long long)((cfg->rev_limit << 12) / 60) << 12) / cfg->gear_ratio[cfg->gear_count];
    x = cfg->mass;
    switch (cfg->drivetrain) {
    case 0:
        x += cfg->c4bc;
        break;
    case 1:
        x += cfg->c4be;
        break;
    }
    d = (FMUL(cfg->brake_torque_f, cfg->inv_tire_radius[0]) + FMUL(cfg->brake_torque_r, cfg->inv_tire_radius[1])) * 2;
    cfg->c4cc = ((long long)x << 12) / d;
    if (update) {
        car_calc_top_speed(cfg);
    }
}
