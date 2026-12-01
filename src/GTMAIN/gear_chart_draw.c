struct Rect4BDFC {
    short x0, y0, x1, y1;
} __attribute__((aligned(4)));

static inline struct Rect4BDFC make_rect_bdfc(short x0, short y0, short x1, short y1)
{
    struct Rect4BDFC r;
    r.x0 = x0;
    r.y0 = y0;
    r.x1 = x1;
    r.y1 = y1;
    return r;
}

struct Scale4BDFC {
    short sx;
    short sy;
    short dx;
    short dy;
};

struct GearData4BDFC {
    int n_gears;
    unsigned short min_rpm[7];
    unsigned short max_rpm[7];
    unsigned short min_spd[7];
    unsigned short max_spd[7];
    unsigned short pad[2];
};

extern char g_gtmain_unit_rpm_upper[];
#if defined(VERSION_US) || defined(VERSION_EU)
#define k_gtmain_unit_kmh (g_gtmain_unit_rpm_upper + 4)
#define k_gtmain_fmt_rpm_lower (g_gtmain_unit_rpm_upper + 9)
#else
extern char k_gtmain_unit_kmh[];
extern char k_gtmain_fmt_rpm_lower[];
#endif
extern char *k_gtmain_gear_graph_gear_labels[];
extern char g_gtmain_car_specs[];

void font_set_face(int);
int menu_gray_color(int);
void *draw_rect_poly();
void font_set_tint(unsigned int);
void draw_text_fixed_pitch();
int draw_spaced_text();
void car_calc_gear_chart(void *, void *);
int menu_palette_color_gtmain(int, int);
void chart_line_draw();
void crt_sprintf_gtos_alias();
int crt_strlen();

static inline int text_w1(char *s)
{
    return crt_strlen(s) * 7 + 1;
}

static inline int text_w75(char *s)
{
    return crt_strlen(s) * 7 - 75;
}

#include "dyno_format.h"

static const struct Scale4BDFC initial_gear_scale = { 110, 74, 350, 1 };
const char dyno_decimal_format[4] = "%d";

void gear_chart_draw(int ot, int x, int y, int alpha, int sel_gear, int tx, int ty)
{
    struct GearData4BDFC data;
    struct Rect4BDFC r;
    char str[16];
    struct Scale4BDFC scale = initial_gear_scale;
    int col;
    int n_gears;
    struct GearData4BDFC *dp;
    int peak_rpm;
    int y80;
    int i;
    
    font_set_face(1);
    col = menu_gray_color(alpha - (alpha >> 2));
    r = make_rect_bdfc(x, y, x + 1, y + 79);
    draw_rect_poly(ot, &r, col);
    r = make_rect_bdfc(x, y + 78, x + 109, y + 79);
    draw_rect_poly(ot, &r, col);
    font_set_tint(col);
    draw_text_fixed_pitch(ot, x + 4, y - 4, g_gtmain_unit_rpm_upper, 7, 1);
    draw_spaced_text(ot, x + 94, y + 69, k_gtmain_unit_kmh, 0);

    dp = &data;
    i = 0;
    car_calc_gear_chart(g_gtmain_car_specs, dp);
    n_gears = data.n_gears;
    peak_rpm = data.max_rpm[n_gears - 1];
    scale.dy = peak_rpm;
    font_set_tint(menu_palette_color_gtmain(7, alpha >> 1));
    y80 = y + 80;

    for (; i < n_gears; i++) {
        int line_col = 2;
        struct GearData4BDFC *p = (struct GearData4BDFC *)((char *)dp + i * 2);
        if (sel_gear == i) {
            chart_line_draw(ot, x, y80, 0, p->max_rpm[0], p->max_spd[0], p->max_rpm[0], &scale, 7, alpha >> 1);
            crt_sprintf_gtos_alias(str, dyno_decimal_format, p->max_rpm[0]);
            draw_text_fixed_pitch(ot, x - text_w1(str), y80 - (p->max_rpm[0] * 74) / peak_rpm - 4, str, 7, 1);

            chart_line_draw(ot, x, y80, 0, p->min_rpm[0], p->min_spd[0], p->min_rpm[0], &scale, 7, alpha >> 1);
            crt_sprintf_gtos_alias(str, dyno_decimal_format, p->min_rpm[0]);
            draw_text_fixed_pitch(ot, x - text_w1(str), y80 - (p->min_rpm[0] * 74) / peak_rpm - 4, str, 7, 1);
            line_col = 4;
        }
        chart_line_draw(ot, x, y80, p->min_spd[0], p->min_rpm[0], p->max_spd[0], p->max_rpm[0], &scale, line_col, alpha);
    }

    font_set_tint(menu_palette_color_gtmain(6, alpha >> 2));
    {
        int half_a = alpha >> 1;
        for (i = 100; i < 400; i += 100) {
            chart_line_draw(ot, x, y80, i, 0, i, (peak_rpm * 80) / 74, &scale, 5, half_a);
            crt_sprintf_gtos_alias(str, dyno_decimal_format, i);
            draw_spaced_text(ot, x + (i * 110) / 350 - 16, y + 80, str, 0);
        }

        for (i = 2000; i < peak_rpm; i += 2000) {
            chart_line_draw(ot, x, y80, 0, i, 350, i, &scale, 5, half_a);
            crt_sprintf_gtos_alias(str, dyno_decimal_format, i);
            draw_text_fixed_pitch(ot + 4, x - text_w1(str), y80 - (i * 74) / peak_rpm, str, 7, 1);
        }

        {
            int len;
            chart_line_draw(ot, x, y80, 0, peak_rpm, 350, peak_rpm, &scale, 5, half_a);
            crt_sprintf_gtos_alias(str, dyno_decimal_format, peak_rpm);
            len = crt_strlen(str);
            font_set_tint(menu_palette_color_gtmain(6, alpha >> 1));
            {
                int w = len * 7 + 1;
                draw_text_fixed_pitch(ot, x - w, y + 2, str, 7, 1);
            }
        }
    }

    for (i = 0; i < n_gears - 1; i++) {
        font_set_tint(menu_gray_color(alpha >> 1));
        crt_sprintf_gtos_alias(str, "--%s", k_gtmain_gear_graph_gear_labels[i]);
        draw_text_fixed_pitch(ot, tx, ty, str, 7, 1);
        draw_text_fixed_pitch(ot, tx + 75, ty, k_gtmain_unit_kmh, 7, 1);
        font_set_tint(menu_palette_color_gtmain(6, alpha >> 1));
        crt_sprintf_gtos_alias(str, dyno_decimal_format, data.max_spd[i]);
        draw_text_fixed_pitch(ot, tx - text_w75(str), ty, str, 7, 1);
        ty += 9;
    }

    font_set_tint(menu_gray_color(alpha >> 1));
    crt_sprintf_gtos_alias(str, k_gtmain_fmt_rpm_lower, data.max_rpm[0]);
    draw_text_fixed_pitch(ot, tx + 47, ty + 2, str, 7, 1);
}

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_tune_empty[];
extern char g_gear_label_1[];
extern char g_gear_label_2[];
extern char g_gear_label_3[];
extern char g_gear_label_4[];
extern char g_gear_label_5[];
extern char g_gear_label_6[];
char *k_gtmain_gear_graph_gear_labels[7] = {
    g_gear_label_1, g_gear_label_2, g_gear_label_3, g_gear_label_4,
    g_gear_label_5, g_gear_label_6, g_tune_empty
};
#else
extern char g_tune_empty[];
extern char g_jp_str_80092F54[], g_jp_str_80092F58[], g_jp_str_80092F5C[];
extern char g_jp_str_80092F60[], g_jp_str_80092F64[], g_jp_str_80092F68[];
char *k_gtmain_gear_graph_gear_labels[7] = {
    g_jp_str_80092F54, g_jp_str_80092F58, g_jp_str_80092F5C,
    g_jp_str_80092F60, g_jp_str_80092F64, g_jp_str_80092F68, g_tune_empty
};
#endif
