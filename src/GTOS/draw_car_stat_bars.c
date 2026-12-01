typedef struct { short x0, y0, x1, y1; } __attribute__((aligned(4))) Rect;
static __inline__ void set_rect(Rect *dst, short x0, short y0, short x1, short y1)
{
    Rect t = { x0, y0, x1, y1 };
    *dst = t;
}
int pack_gray_rgb(int);
void add_rect_f4(int, Rect *, int);

static void draw_stat_bar(int a0, int a1, int a2, int a3, int a4, int a5)
{
    Rect r;
    int i;

    if (a5 < a4) {
        a4 = a5;
    }
    for (i = 0; i < 4; i++) {
        int x = a1 + (i + 1) * 8;
        set_rect(&r, x, a2, x, a2 + 6);
        add_rect_f4(a0, &r, pack_gray_rgb((a3 * 40) / 255));
    }
    if (a4 > 0) {
        int w = (a4 * 40) / 255;
        int red = (a4 * a3) / 255;
        int blue = ((255 - a4) * a3) / 255;
        set_rect(&r, a1, a2, a1 + w - 1, a2 + 6);
        add_rect_f4(a0, &r, (red & 0xff) | ((blue & 0xff) << 16));
    }
    set_rect(&r, a1, a2, a1 + 39, a2 + 6);
    add_rect_f4(a0, &r, pack_gray_rgb((a3 * 40) / 255));
}

static void draw_stat_bar(int, int, int, int, int, int);
int draw_text_kerned(int, int, int, int, int);
void bmp_font_select(int);
void font_set_code(int);
void bmp_font_set_color(unsigned int);

#if defined(VERSION_US)
extern char g_gtos_us_car_stat_labels[];
#define STAT_LABELS g_gtos_us_car_stat_labels
#elif defined(VERSION_EU)
extern char g_gtos_eu_car_stat_labels[];
#define STAT_LABELS g_gtos_eu_car_stat_labels
#else
extern char k_gtos_jp_car_stat_max_speed_label[];
extern char k_gtos_jp_car_stat_accel_label[];
extern char k_gtos_jp_car_stat_handling_label[];
#endif

void draw_car_stat_bars(int a0, int a1, int x, int y, int brightness, int index)
{
    unsigned char *stats = (unsigned char *)a1 + index * 4;
    int limit;
    int barX;
#if defined(VERSION_US) || defined(VERSION_EU)
    int labelX;
    char *labels;
#endif

    if (stats[0] < 27) {
        stats[0]++;
    }
    limit = stats[0];
    limit -= 12;
    if (limit < 0) {
        limit = 0;
    }
    limit *= 17;
    barX = x + 75;
    draw_stat_bar(a0, barX, y, brightness, stats[1], limit);
    draw_stat_bar(a0, barX, y + 9, brightness, stats[2], limit);
    draw_stat_bar(a0, barX, y + 18, brightness, stats[3], limit);
    bmp_font_set_color(pack_gray_rgb(brightness >> 2));
    bmp_font_select(1);
    font_set_code(0);
#if defined(VERSION_US) || defined(VERSION_EU)
    labelX = x - 2;
    labels = STAT_LABELS;
    draw_text_kerned(a0, labelX, y - 1, (int)labels, 0);
    draw_text_kerned(a0, labelX, y + 8, (int)(labels + 14), 0);
    draw_text_kerned(a0, labelX, y + 17, (int)(labels + 27), 0);
#else
    draw_text_kerned(a0, x, y - 1, (int)k_gtos_jp_car_stat_max_speed_label, 0);
    draw_text_kerned(a0, x, y + 8, (int)k_gtos_jp_car_stat_accel_label, 0);
    draw_text_kerned(a0, x, y + 17, (int)k_gtos_jp_car_stat_handling_label, 0);
#endif
}
