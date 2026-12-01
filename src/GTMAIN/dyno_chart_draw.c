#include "dyno_format.h"

struct DynoChartRect {
    short x0, y0, x1, y1;
} __attribute__((aligned(4)));

static inline struct DynoChartRect make_rect(short x0, short y0, short x1, short y1)
{
    struct DynoChartRect r;
    r.x0 = x0;
    r.y0 = y0;
    r.x1 = x1;
    r.y1 = y1;
    return r;
}

struct DynoChartScale {
    short sx;
    short sy;
    short dx;
    short dy;
};

extern char g_gtmain_unit_power_ps[];
#if defined(VERSION_US) || defined(VERSION_EU)
#define STR_80092CC0 (g_gtmain_unit_power_ps + 29)
#define STR_80092CCC (g_gtmain_unit_power_ps + 38)
#define STR_80092CD0 (g_gtmain_unit_power_ps + 44)
#define STR_80092CD8 (g_gtmain_unit_power_ps + 51)
#define STR_80092CDC (g_gtmain_unit_power_ps + 55)
#define STR_80092CE8 (g_gtmain_unit_power_ps + 71)
#else
extern char k_gtmain_unit_x1000_rpm[];
extern char k_gtmain_unit_torque_kgm[];
extern int g_gtmain_unit_torque_kgm_slash;
extern char k_gtmain_unit_power_ps_slash[];
extern char g_gtmain_str_max_power[];
extern char k_gtmain_str_max_torque[];
#define STR_80092CC0 k_gtmain_unit_x1000_rpm
#define STR_80092CCC k_gtmain_unit_torque_kgm
#define STR_80092CD0 ((char *)&g_gtmain_unit_torque_kgm_slash)
#define STR_80092CD8 k_gtmain_unit_power_ps_slash
#define STR_80092CDC g_gtmain_str_max_power
#define STR_80092CE8 k_gtmain_str_max_torque
#endif

void font_set_face(int);
int menu_gray_color(int);
void *draw_rect_poly();
void font_set_tint(unsigned int);
void draw_text_fixed_pitch();
int draw_spaced_text();
int menu_palette_color_gtmain(int, int);
void chart_line_draw();
void chart_curve_draw(int, int, int, int, int, unsigned short *, unsigned short *, int, int);
void dyno_peak_draw();
void dyno_peak_draw_us();
void dyno_peak_draw_eu();
void crt_sprintf_gtos_alias();
int crt_strlen();

void dyno_chart_draw(int ot, int x, int y, int alpha, struct DynoData *data, int curve_alpha,
                   int px, int py, int tx, int ty, int draw_axes, int draw_text)
{
    struct DynoChartScale scale = { 95, 100, 1, 1 };
    struct DynoChartRect r;
    char str[16];
    int col;
    int n_points;
    struct DynoCurve *curve;
    int half_alpha;
    int max_torque;
    int q_alpha;
    int y100;
    int max_rpm;
    int max_power;
    int step;
    int i;
    int len;

    q_alpha = alpha >> 2;
    curve = &data->curve;
    col = menu_gray_color(alpha - q_alpha);
    font_set_face(1);
    y100 = y + 100;
    half_alpha = alpha >> 1;
    font_set_tint(col);

    if (draw_axes) {
        draw_text_fixed_pitch(ot, x - 16, y - 4, g_gtmain_unit_power_ps, 7, 1);
        draw_text_fixed_pitch(ot, x + 101, y - 4, STR_80092CCC, 7, 1);
        draw_spaced_text(ot, x + 76, y + 91, STR_80092CC0, 0);
        r = make_rect(x, y, x + 1, y + 99);
        draw_rect_poly(ot, &r, col);
        r = make_rect(x + 99, y, x + 99, y + 99);
        draw_rect_poly(ot, &r, col);
        r = make_rect(x, y + 100, x + 99, y + 101);
        draw_rect_poly(ot, &r, col);
    }

    max_torque = data->max_torque;
    max_rpm = data->max_rpm;
    max_power = data->max_power;
    n_points = data->curve.n_points;
    scale.dx = max_rpm;
    scale.dy = max_power;

    if (draw_axes) {
        font_set_tint(menu_palette_color_gtmain(6, q_alpha));
        for (i = 2000; i < max_rpm; i += 2000) {
            chart_line_draw(ot, x, y100, i, 0, i, max_power, &scale, 5, half_alpha);
            crt_sprintf_gtos_alias(str, dyno_decimal_format, i / 1000);
            draw_spaced_text(ot, x + (i * 95) / max_rpm - 4, y100 + 2, str, 0);
        }
    }

    scale.sy = 95;
    chart_curve_draw(ot, x, y100, curve_alpha, n_points - 1, curve->rpm, curve->power, (int)&scale, 2);

    if (draw_axes) {
        scale.sx = 100;
        font_set_tint(menu_palette_color_gtmain(2, alpha >> 1));
        step = 100;
        if (max_power > 600) {
            step = 200;
        }
        for (i = step; i < max_power; i += step) {
            int dy;
            int w;
            chart_line_draw(ot, x, y100, 0, i, max_rpm, i, &scale, 7, half_alpha);
            crt_sprintf_gtos_alias(str, dyno_decimal_format, i);
            len = crt_strlen(str);
            dy = (i * 95) / max_power + 4;
            w = len * 7 + 1;
            draw_text_fixed_pitch(ot + 4, x - w, y100 - dy, str, 7, 1);
        }
    }

    scale.sx = 95;
    scale.sy = 80;
    scale.dy = max_torque;
    chart_curve_draw(ot, x, y100, curve_alpha, n_points - 1, curve->rpm, curve->torque, (int)&scale, 4);

    if (draw_axes) {
        scale.sx = 100;
        font_set_tint(menu_palette_color_gtmain(4, alpha >> 1));
        step = 100;
        if (max_torque > 600) {
            step = 200;
        }
        for (i = step; i < max_torque + step; i += step) {
            int dy;
            chart_line_draw(ot, x, y100, 0, i, max_rpm, i, &scale, 5, half_alpha);
            crt_sprintf_gtos_alias(str, dyno_decimal_format, i / 10);
            dy = (i * 80) / max_torque + 4;
            draw_text_fixed_pitch(ot + 4, x + 101, y100 - dy, str, 7, 1);
        }
    }

    if (draw_text) {
        crt_sprintf_gtos_alias(str, dyno_decimal_format, curve->peak_power);
#ifdef VERSION_US
        dyno_peak_draw_us(ot, px, py, alpha, curve->peak_power_rpm, str, STR_80092CD8, 2, STR_80092CDC);
#elif defined(VERSION_EU)
        dyno_peak_draw_eu(ot, px, py, alpha, curve->peak_power_rpm, str, STR_80092CD8, 2, STR_80092CDC);
#else
        dyno_peak_draw(ot, px, py, alpha, curve->peak_power_rpm, str, STR_80092CD8, 2, STR_80092CDC);
#endif
        max_torque = curve->peak_torque;
        i = max_torque / 10;
        crt_sprintf_gtos_alias(str, dyno_decimal_format, i);
        len = crt_strlen(str);
        str[len] = '.';
        str[len + 1] = (max_torque - i * 10) + '0';
        str[len + 2] = '\0';
#ifdef VERSION_US
        dyno_peak_draw_us(ot, tx, ty, alpha, curve->peak_torque_rpm, str, STR_80092CD0, 4, STR_80092CE8);
#elif defined(VERSION_EU)
        dyno_peak_draw_eu(ot, tx, ty, alpha, curve->peak_torque_rpm, str, STR_80092CD0, 4, STR_80092CE8);
#else
        dyno_peak_draw(ot, tx, ty, alpha, curve->peak_torque_rpm, str, STR_80092CD0, 4, STR_80092CE8);
#endif
    }
}
