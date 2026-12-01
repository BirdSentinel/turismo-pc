#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_jp_str_80092C9C[];
extern char g_jp_str_80092CA0[];
#endif
typedef union {
    struct {
        short x, y;
    } s;
    int w;
#if defined(VERSION_US) || defined(VERSION_EU)
    int weight;
#endif
} Pt;

typedef struct {
    Pt v[2];
} Seg;

extern char g_gtmain_race_entries[];
extern char g_gtmain_car_specs[];
extern char *k_gtmain_drivetrain_label_table[];
extern unsigned short g_gtmain_champ_points[];
extern char k_gtmain_podium_rank_color_table[][4];
extern char blink_phase[];
extern int g_gtmain_pit_menu_status;
extern char g_gtmain_unit_power_ps[];
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_loc_string_block[];
#ifdef VERSION_US
extern unsigned char g_gtmain_us_language_index;
#else
extern int g_gtmain_eu_language_index;
#endif
#endif

int menu_palette_color_gtmain(int, int);
int menu_gray_color(int);
void font_set_face(int);
void font_set_tint(int);
int car_name_by_index(int);
int draw_rect_outline(unsigned int *ot, unsigned int *rect, unsigned int color);
int car_measure_dyno(void *, void *, unsigned short *);
void draw_text_fixed_pitch(int, int, int, char *, int, int);
int draw_spaced_text(int, int, int, int, int);
int crt_sprintf_gtos_alias(char *, const char *, ...);
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_jp_str_80092CA4[];
#endif
int crt_strlen(char *);
void format_power(char *text, int value, char *suffix);
void tune_details_row_draw(int ot, int x, int y, int color, int car, int rank)
{
    int work1[16];
    unsigned short work2[56];
    char buf[32];
    Seg line;
    Seg seg;
    char *rec;
    int icon;
    char *name;
    int c;
    int i;
    int sx0;
    int sy;
    int sx1;
    int one;
    int w;
#if defined(VERSION_US) || defined(VERSION_EU)
    int weight;
#endif

    rec = g_gtmain_car_specs + car * 386;
    icon = car_name_by_index(*(unsigned short *)(g_gtmain_race_entries + car * 76));
    name = k_gtmain_drivetrain_label_table[*(unsigned char *)(rec + 138)];
    sx0 = x + 24;
    sy = y + 25;
    sx1 = x + 343;
#if defined(VERSION_US) || defined(VERSION_EU)
    __asm__ ("" : "=r" (sx1) : "0" (sx1));
    __asm__ ("" : "=r" (sx0) : "0" (sx0));
    __asm__ ("" : "=r" (sy) : "0" (sy));
#endif
    seg.v[0].s.x = sx0;
    seg.v[0].s.y = sy;
    seg.v[1].s.x = sx1;
    seg.v[1].s.y = sy;
    line = seg;
    draw_rect_outline((unsigned int *)ot, (unsigned int *)line.v, menu_palette_color_gtmain(5, color << 1) | 0x2000000);
    font_set_face(2);
    buf[0] = rank + '1';
    buf[1] = '.';
    buf[2] = 0;
    if (*(char *)&g_gtmain_pit_menu_status == 0) {
        c = 6;
    } else {
        i = rank;
        if (i >= 4) {
            i = 3;
        }
        c = k_gtmain_podium_rank_color_table[i][blink_phase[0] & 3];
    }
#if !defined(VERSION_US) && !defined(VERSION_EU)
    /* kept: the plain form compiles differently; cause not established */
    __asm__ ("" : "=r" (c) : "0" (c));
    __asm__ ("" : "=r" (c) : "0" (c));
#endif
    font_set_tint(menu_palette_color_gtmain(c, color));
    one = 1;
    draw_text_fixed_pitch(ot, x, y + 4, buf, 8, one);
    font_set_tint(menu_gray_color(color));
#if defined(VERSION_US) || defined(VERSION_EU)
    if (car == 0) {
        font_set_tint(menu_palette_color_gtmain(7, color));
    }
#endif
    draw_spaced_text(ot, x + 24, y - 1, icon, 0);
#if defined(VERSION_US) || defined(VERSION_EU)
    crt_sprintf_gtos_alias(buf, g_gtmain_loc_string_block + 0xc24, g_gtmain_champ_points[car]);
#else
    crt_sprintf_gtos_alias(buf, g_jp_str_80092CA4, g_gtmain_champ_points[car]);
#endif
    w = crt_strlen(buf) * 8 - 266;
    draw_text_fixed_pitch(ot, x - w, y + 4, buf, 8, 2);
    font_set_face(1);
    font_set_tint(menu_palette_color_gtmain(0, color));
#if defined(VERSION_US) || defined(VERSION_EU)
    draw_text_fixed_pitch(ot, x + 32, y + 16, name, 8, one);
#else
    draw_text_fixed_pitch(ot, x + 48, y + 16, name, 8, one);
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
    format_power(buf, car_measure_dyno(rec, work1, work2), g_gtmain_loc_string_block + 0xc1e);
#else
    format_power(buf, car_measure_dyno(rec, work1, work2), g_jp_str_80092C9C);
#endif
    draw_text_fixed_pitch(ot, x + 88, y + 16, buf, 8, one);
#if defined(VERSION_US) || defined(VERSION_EU)
    weight = *(short *)(rec + 90);
#ifdef VERSION_US
    if (g_gtmain_us_language_index == 0)
#else
    if (*(unsigned char *)&g_gtmain_eu_language_index == 0)
#endif
    {
        weight = weight * 22046 / 10000;
    }
    format_power(buf, weight, g_gtmain_loc_string_block + 0xc21);
#else
    format_power(buf, *(short *)(rec + 90), g_jp_str_80092CA0);
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
    draw_text_fixed_pitch(ot, x + 152, y + 16, buf, 8, one);
#else
    draw_text_fixed_pitch(ot, x + 144, y + 16, buf, 8, one);
#endif
#if !defined(VERSION_US) && !defined(VERSION_EU)
    __asm__ volatile ("" : "=r" (sx0), "=r" (sy), "=r" (sx1));
#endif
}
