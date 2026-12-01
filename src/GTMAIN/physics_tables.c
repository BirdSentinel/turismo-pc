#include "race_setup.h"

extern short g_gtmain_throttle_rise_rate[2];
extern short g_gtmain_throttle_fall_rate[2];
extern short g_gtmain_brake_rise_rate[2];
extern short g_gtmain_brake_fall_rate[2];
extern short g_gtmain_handbrake_rise_rate[2];
extern short g_gtmain_handbrake_fall_rate[2];
extern int frame_rate;

static void physics_unpack_constants(void);

#include "gt_phys_math.h"

typedef struct {
    unsigned short count;
    char extrap_lo;
    char extrap_hi;
    int *xs;
    int *ys;
} EngineCurve;

int curve_eval_i32(EngineCurve *c, int x)
{
    unsigned short idx;
    unsigned short lo;
    unsigned short hi;
    int x0;
    int x1;
    int y0;
    int y1;

    idx = c->count - 1;
    x0 = c->xs[0];
    x1 = c->xs[idx];

    if (x <= x0) {
        x1 = c->xs[1];
        y0 = c->ys[0];
        y1 = c->ys[1];
        if (x != x0) {
            if (c->extrap_lo != 0) {
                return y1 + (int)(((long long)FMUL(y0 - y1, x - x1) << 12) / (x0 - x1));
            }
        }
        return y0;
    }

    hi = idx;
    if (x >= x1) {
        x0 = c->xs[idx - 1];
        y0 = c->ys[idx - 1];
        y1 = c->ys[idx];
        if (x1 != x) {
            if (c->extrap_hi != 0) {
                return y0 + (int)(((long long)FMUL(y1 - y0, x - x0) << 12) / (x1 - x0));
            }
        }
        return y1;
    }

    lo = 0;
    if (hi - lo >= 4) {
        do {
            idx = (hi + lo) >> 1;
            if (x < c->xs[idx]) {
                hi = idx;
            } else if (x == c->xs[idx]) {
                return c->ys[idx];
            } else {
                lo = idx;
            }
        } while (hi - lo >= 4);
    }

    if (lo == hi) {
        return c->ys[lo];
    }

    for (idx = lo; idx < hi; idx++) {
        if (x < c->xs[idx]) {
            break;
        }
    }
    x0 = c->xs[idx - 1];
    x1 = c->xs[idx];
    y0 = c->ys[idx - 1];
    y1 = c->ys[idx];

    if (x != x0) {
        return (int)(((long long)(FMUL(x - x0, y1) + FMUL(x1 - x, y0)) << 12) / (x1 - x0));
    }
    return y0;
}

struct DragCurve {
    unsigned short count;
    char extrap_lo;
    char extrap_hi;
    int *xs;
    int *ys;
};

extern unsigned char g_gtmain_assist_gains_src_bytes[7];
int g_gtmain_air_density_q12 = 0x0ccd;
int g_gtmain_slipstream_min_drag_q12 = 0x0400;
static int g_gtmain_rolling_drag_speed_xs[8] = { 0, 4552, 22760, 66004, 132008, 227600, 350504, 455200 };
static int g_gtmain_rolling_drag_coeff_ys[8] = { 0, 0, 41, 61, 131, 295, 590, 1044 };
static int g_gtmain_rolling_drag_point_count = 8;
int g_gtmain_tcs_base_scale_q12 = 0x1000;
int g_gtmain_tcs_slip_gain_q12 = 0x800;
int g_gtmain_abs_front_base_scale_q12 = 0xccc;
int g_gtmain_abs_rear_base_scale_q12 = 0xccc;
int g_gtmain_steer_spring_gain_q12 = 0x64000;
int g_gtmain_steer_damper_gain_q12 = 0x5000;
int g_gtmain_steer_return_gain_q12 = 0x32000;
extern unsigned char g_gtmain_aero_density_src_bytes[2];
extern unsigned char g_gtmain_rolling_drag_count_src;
extern unsigned char g_gtmain_rolling_drag_xs_src[8];
extern unsigned char g_gtmain_rolling_drag_ys_src[8];
extern unsigned char g_gtmain_surface_ripple_src_pct[8];
extern unsigned char g_gtmain_surface_grip_src_pct[8];
extern unsigned char g_gtmain_surface_drag_src_tenths[8];

/* Consecutive byte tables (no word alignment between the fields). */
static unsigned char drag_setup[48] = {
    8, 2, 8,
    0, 2, 10, 29, 58, 100, 154, 200,
    0, 0, 10, 15, 32, 72, 144, 255,
    0, 0, 50, 50, 100, 100, 0, 0,
    100, 90, 80, 80, 80, 80, 80, 100,
    1, 2, 128, 255, 255, 128, 128, 10,
    100, 5, 80, 80, 100
};

/* The final two bytes read from g_gtmain_assist_gains_src_bytes are the low bytes of g_gtmain_ai_rank_pace_table[0]. */
asm("\t.globl g_gtmain_aero_density_src_bytes\ng_gtmain_aero_density_src_bytes = drag_setup\n"
    "\t.globl g_gtmain_rolling_drag_count_src\ng_gtmain_rolling_drag_count_src = drag_setup + 2\n"
    "\t.globl g_gtmain_rolling_drag_xs_src\ng_gtmain_rolling_drag_xs_src = drag_setup + 3\n"
    "\t.globl g_gtmain_rolling_drag_ys_src\ng_gtmain_rolling_drag_ys_src = drag_setup + 11\n"
    "\t.globl g_gtmain_surface_ripple_src_pct\ng_gtmain_surface_ripple_src_pct = drag_setup + 19\n"
    "\t.globl g_gtmain_surface_grip_src_pct\ng_gtmain_surface_grip_src_pct = drag_setup + 27\n"
    "\t.globl g_gtmain_surface_drag_src_tenths\ng_gtmain_surface_drag_src_tenths = drag_setup + 35\n"
    "\t.globl g_gtmain_assist_gains_src_bytes\ng_gtmain_assist_gains_src_bytes = drag_setup + 43\n");

int g_gtmain_ai_rank_pace_table[7] = { 12805, 4096, 4096, 4096, 4096, 4096, 4096 };
int g_gtmain_tire_temp_max = 0;
int g_gtmain_tire_hot_grip_loss_q12 = 0;
int g_gtmain_tire_pit_grip_thresh_q12 = 4096;
int g_gtmain_tire_temp_cold_min = 0;
unsigned short g_gtmain_tire_cold_grip_loss_q12[2] = { 0, 0 };
int g_gtmain_tire_temp_warn_thresh = 0;
int g_gtmain_tire_warn_grip_loss_q12 = 0;
char g_gtmain_surface_grip_scale_q12[16] = { 0, 16, 0, 16, 170, 10, 170, 10, 170, 10, 170, 10, 170, 10, 0, 16 };
int g_gtmain_surface_drag_scale_q12[8] = { 409, 4096, 2730, 6144, 6144, 6144, 2730, 4096 };
int g_gtmain_oval_frame_origin[3] = { 0, 0, 0 };
unsigned short g_gtmain_oval_frame_axis_x[4] = { 0, 0, 4096, 0 };
unsigned short g_gtmain_oval_frame_axis_y[4] = { 4096, 0, 0, 0 };
short surface_ripple_scale[8] = { 0, 0, 2048, 2048, 4096, 4096, 0, 0 };
extern struct DragCurve g_gtmain_aero_drag_curve;

static void physics_unpack_constants(void)
{
    int i;

    g_gtmain_air_density_q12 = (g_gtmain_aero_density_src_bytes[0] << 12) / 10;
    if (g_gtmain_aero_density_src_bytes[0] != 0) {
        g_gtmain_slipstream_min_drag_q12 = (g_gtmain_aero_density_src_bytes[1] << 12) / g_gtmain_aero_density_src_bytes[0];
    } else {
        g_gtmain_slipstream_min_drag_q12 = 0;
    }

    g_gtmain_rolling_drag_point_count = g_gtmain_rolling_drag_count_src;
    for (i = 0; i < g_gtmain_rolling_drag_point_count; i++) {
        g_gtmain_rolling_drag_speed_xs[i] = g_gtmain_rolling_drag_xs_src[i] * 2276;
        g_gtmain_rolling_drag_coeff_ys[i] = (g_gtmain_rolling_drag_ys_src[i] << 12) / 1000;
    }

    for (i = 0; i < 8; i++) {
        surface_ripple_scale[i] = (g_gtmain_surface_ripple_src_pct[i] << 12) / 100;
    }

    for (i = 0; i < 8; i++) {
        ((short *)g_gtmain_surface_grip_scale_q12)[i] = (g_gtmain_surface_grip_src_pct[i] << 12) / 100;
    }

    for (i = 0; i < 8; i++) {
        g_gtmain_surface_drag_scale_q12[i] = (g_gtmain_surface_drag_src_tenths[i] << 12) / 10;
    }

    g_gtmain_tcs_base_scale_q12 = (g_gtmain_assist_gains_src_bytes[0] << 12) / 100;
    g_gtmain_tcs_slip_gain_q12 = (g_gtmain_assist_gains_src_bytes[1] << 12) / 10;
    g_gtmain_abs_front_base_scale_q12 = (g_gtmain_assist_gains_src_bytes[2] << 12) / 100;
    g_gtmain_abs_rear_base_scale_q12 = (g_gtmain_assist_gains_src_bytes[3] << 12) / 100;
    g_gtmain_steer_spring_gain_q12 = g_gtmain_assist_gains_src_bytes[4] << 12;
    g_gtmain_steer_damper_gain_q12 = g_gtmain_assist_gains_src_bytes[5] << 12;
    g_gtmain_steer_return_gain_q12 = g_gtmain_assist_gains_src_bytes[6] << 12;

    g_gtmain_aero_drag_curve.count = g_gtmain_rolling_drag_point_count;
    g_gtmain_aero_drag_curve.extrap_lo = 0;
    g_gtmain_aero_drag_curve.extrap_hi = 0;
    g_gtmain_aero_drag_curve.xs = g_gtmain_rolling_drag_speed_xs;
    g_gtmain_aero_drag_curve.ys = g_gtmain_rolling_drag_coeff_ys;
}

void physics_init_tables(void)
{
    int i;

    physics_unpack_constants();

    for (i = 0; i < 4; i++) {
        g_gtmain_race_setup_block.ai_drive[i].steer_gain = (g_gtmain_race_setup_block.ai_drive_src[i].steer_gain << 12) / 100;
        g_gtmain_race_setup_block.ai_drive[i].lookahead_from = g_gtmain_race_setup_block.ai_drive_src[i].lookahead_from << 16;
        g_gtmain_race_setup_block.ai_drive[i].lookahead_to = g_gtmain_race_setup_block.ai_drive_src[i].lookahead_to << 16;
        g_gtmain_race_setup_block.ai_drive[i].lookahead_rate = 0x1000000LL / (g_gtmain_race_setup_block.ai_drive_src[i].lookahead_rate * 2276);
        g_gtmain_race_setup_block.ai_drive[i].brake_grip = (g_gtmain_race_setup_block.ai_drive_src[i].brake_grip << 12) / 100;
        g_gtmain_race_setup_block.ai_drive[i].corner_speed_gain = (g_gtmain_race_setup_block.ai_drive_src[i].corner_speed_gain << 12) / 100;
        g_gtmain_race_setup_block.ai_drive[i].corner_speed_offset = (g_gtmain_race_setup_block.ai_drive_src[i].corner_speed_offset - 100) * 1138;
        g_gtmain_race_setup_block.ai_drive[i].oversteer_throttle_cut = (g_gtmain_race_setup_block.ai_drive_src[i].oversteer_throttle_cut << 12) / 100;
        g_gtmain_race_setup_block.ai_drive[i].oversteer_brake = (g_gtmain_race_setup_block.ai_drive_src[i].oversteer_brake << 12) / 100;
    }

    for (i = 0; i < 4; i++) {
        if (g_gtmain_race_setup_block.corner_speed_mult_adds == 0) {
            g_gtmain_race_setup_block.ai_drive[i].corner_speed_gain = (g_gtmain_race_setup_block.ai_drive[i].corner_speed_gain * g_gtmain_race_setup_block.corner_speed_mult[i]) / 100;
            g_gtmain_race_setup_block.ai_drive[i].corner_speed_offset = (g_gtmain_race_setup_block.ai_drive[i].corner_speed_offset * g_gtmain_race_setup_block.corner_speed_mult[i]) / 100;
        } else {
            g_gtmain_race_setup_block.ai_drive[i].corner_speed_offset += (g_gtmain_race_setup_block.corner_speed_mult[i] - 100) * 1138;
        }
        g_gtmain_race_setup_block.ai_drive[i].brake_grip = (g_gtmain_race_setup_block.ai_drive[i].brake_grip * g_gtmain_race_setup_block.brake_grip_mult[i]) / 100;
    }

    if (g_gtmain_race_setup_block.tire_temperature.max_temperature != 0 && g_gtmain_race_setup_block.tire_temperature.warn_temperature < g_gtmain_race_setup_block.tire_temperature.max_temperature &&
        g_gtmain_race_setup_block.tire_temperature.warn_grip_loss < g_gtmain_race_setup_block.tire_temperature.hot_grip_loss && g_gtmain_race_setup_block.tire_temperature.pit_grip_thresh < g_gtmain_race_setup_block.tire_temperature.hot_grip_loss) {
        g_gtmain_tire_temp_max = g_gtmain_race_setup_block.tire_temperature.max_temperature * 10000;
        g_gtmain_tire_hot_grip_loss_q12 = (g_gtmain_race_setup_block.tire_temperature.hot_grip_loss << 12) / 100;
        g_gtmain_tire_pit_grip_thresh_q12 = ((100 - g_gtmain_race_setup_block.tire_temperature.pit_grip_thresh) << 12) / 100;
        g_gtmain_tire_temp_cold_min = (-g_gtmain_race_setup_block.tire_temperature.min_temperature) * 10000;
        *(int *)g_gtmain_tire_cold_grip_loss_q12 = (g_gtmain_race_setup_block.tire_temperature.cold_grip_loss << 12) / 100;
        g_gtmain_tire_temp_warn_thresh = g_gtmain_race_setup_block.tire_temperature.warn_temperature * 10000;
        g_gtmain_tire_warn_grip_loss_q12 = (g_gtmain_race_setup_block.tire_temperature.warn_grip_loss << 12) / 100;
    } else {
        g_gtmain_tire_temp_max = 0;
        g_gtmain_tire_hot_grip_loss_q12 = 0;
        g_gtmain_tire_pit_grip_thresh_q12 = 0;
        g_gtmain_tire_temp_cold_min = 0;
        *(int *)g_gtmain_tire_cold_grip_loss_q12 = 0;
        g_gtmain_tire_temp_warn_thresh = 0;
        g_gtmain_tire_warn_grip_loss_q12 = 0;
    }

    for (i = 0; i < 2; i++) {
        struct PlayerControls *controls = g_gtmain_race_setup_block.controls;
        g_gtmain_throttle_rise_rate[i] = 409600 / (controls[i].throttle_rise * frame_rate);
        g_gtmain_throttle_fall_rate[i] = 409600 / (controls[i].throttle_fall * frame_rate);
        g_gtmain_brake_rise_rate[i] = 409600 / (controls[i].brake_rise * frame_rate);
        g_gtmain_brake_fall_rate[i] = 409600 / (controls[i].brake_fall * frame_rate);
        g_gtmain_handbrake_rise_rate[i] = 409600 / (controls[i].handbrake_rise * frame_rate);
        g_gtmain_handbrake_fall_rate[i] = 409600 / (controls[i].handbrake_fall * frame_rate);

        if (g_gtmain_throttle_rise_rate[i] > 4096) g_gtmain_throttle_rise_rate[i] = 4096;
        if (g_gtmain_throttle_fall_rate[i] > 4096) g_gtmain_throttle_fall_rate[i] = 4096;
        if (g_gtmain_brake_rise_rate[i] > 4096) g_gtmain_brake_rise_rate[i] = 4096;
        if (g_gtmain_brake_fall_rate[i] > 4096) g_gtmain_brake_fall_rate[i] = 4096;
        if (g_gtmain_handbrake_rise_rate[i] > 4096) g_gtmain_handbrake_rise_rate[i] = 4096;
        if (g_gtmain_handbrake_fall_rate[i] > 4096) g_gtmain_handbrake_fall_rate[i] = 4096;
    }
}
