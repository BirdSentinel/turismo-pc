typedef struct { short x0, y0, x1, y1; } __attribute__((aligned(4))) GaugeRect;

extern char k_gtos_analog_gauge_cursor_sprite[];
#if defined(VERSION_US)
extern char g_gtos_us_ctrl_steering_label[];
#define GAUGE_LABELS g_gtos_us_ctrl_steering_label
#elif defined(VERSION_EU)
extern char g_gtos_eu_ctrl_steering_label[];
#define GAUGE_LABELS g_gtos_eu_ctrl_steering_label
#else
extern char k_gtos_jp_ctrl_handle_label[];
extern char k_gtos_jp_ctrl_not_avail_label[];
#endif
int menu_palette_color(int, int);
int pack_gray_rgb(int);
int draw_sprite();
int draw_text_kerned(int, int, int, int, int);
int clamp_int(int, int, int);
int gauge_scale_x(int, int);
void *add_draw_mode(unsigned int *, unsigned short);
void *add_rect_f4(unsigned int *, unsigned int *, unsigned int);
void bmp_font_select(int);
void font_set_code(int);
void bmp_font_set_color(unsigned int);
void *add_rect_outline();

void negcon_draw_steer_capture_gauge(int value, int lo, int hi, int ot, int x, int y, int shade, int reference)
{
    GaugeRect rect;
    GaugeRect coords;
    int halfShade;
    int span;
#if defined(VERSION_US) || defined(VERSION_EU)
    char *labels;
#endif

    bmp_font_select(2);
    font_set_code(0);
    halfShade = shade >> 1;
    bmp_font_set_color(menu_palette_color(7, halfShade));
    span = hi - lo;
#if defined(VERSION_US) || defined(VERSION_EU)
    labels = GAUGE_LABELS;
    draw_text_kerned(ot, x, y + 14, (int)labels, 0);
#else
    draw_text_kerned(ot, x, y + 14, (int)k_gtos_jp_ctrl_handle_label, 0);
#endif
    if (value < 0) {
        bmp_font_set_color(pack_gray_rgb(halfShade));
#if defined(VERSION_US) || defined(VERSION_EU)
        draw_text_kerned(ot, x + 128, y + 14, (int)(labels + 204), 0);
#else
        draw_text_kerned(ot, x + 128, y + 14, (int)k_gtos_jp_ctrl_not_avail_label, 0);
#endif
    } else {
        short top;
        short y1;
        short tx, ty;
        int v;

        value = clamp_int(value, lo, hi);
        v = value - lo;
        tx = x + gauge_scale_x(v, span);
        top = y;
        y1 = y + 1;
        coords.x0 = tx;
        coords.y0 = y1;
        tx = x + gauge_scale_x(v, span);
        ty = y + 6;
        coords.x1 = tx;
        coords.y1 = ty;
        rect = coords;
        draw_sprite((int)k_gtos_analog_gauge_cursor_sprite, ot, x + gauge_scale_x(v, span) - 3, y + 1, halfShade);
        if (reference >= 0) {
            int rv = clamp_int(reference, lo, hi) - lo;
            tx = x + gauge_scale_x(rv, span);
            coords.x0 = tx;
            coords.y0 = y1;
            tx = x + gauge_scale_x(rv, span);
            ty = y + 6;
            coords.x1 = tx;
            coords.y1 = ty;
            rect = coords;
            add_rect_f4((unsigned int *)ot, (unsigned int *)&rect, menu_palette_color(19, shade));
        }
        {
            short rx0 = x - 1;
            short rx1 = x + 257;
            short ry1 = y + 7;
            coords.x0 = rx0;
            coords.x1 = rx1;
            coords.y1 = ry1;
            coords.y0 = top;
            rect = coords;
        }
        add_rect_outline(ot, &rect, pack_gray_rgb(shade));
        add_draw_mode((unsigned int *)ot, 512);
    }
}
