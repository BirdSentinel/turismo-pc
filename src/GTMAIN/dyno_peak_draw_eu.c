#include "dyno_format.h"
#ifdef VERSION_EU
extern char g_gtmain_str_challenge_max_speed_or_eu_rpm[];
int menu_palette_color_gtmain(int, int);
int menu_gray_color(int);
int draw_spaced_text();
void draw_text_fixed_pitch(int, int, int, char *, int, int);
int font_set_face();
int font_set_tint();
int crt_sprintf_gtos_alias(char *, const char *, ...);
int crt_strlen(char *);

void dyno_peak_draw_eu(int ot, int x, int y, int alpha, int peak_val, char *val_str, char *peak_str, int col_id, char *unit_str)
{
    char str[16];
    int half_alpha;
    int col;
    int str_x;

    font_set_face(1);
    half_alpha = alpha >> 1;
    col = menu_palette_color_gtmain(col_id, half_alpha);
    font_set_tint(col);
    draw_spaced_text(ot, x - 112, y, unit_str, 0);
    crt_sprintf_gtos_alias(str, dyno_decimal_format, peak_val);
    font_set_tint(menu_gray_color(alpha >> 2));
    x -= crt_strlen(g_gtmain_str_challenge_max_speed_or_eu_rpm) * 7;
    draw_text_fixed_pitch(ot, x, y + 16, g_gtmain_str_challenge_max_speed_or_eu_rpm, 7, 1);
    x -= crt_strlen(str) * 7;
    str_x = crt_strlen(peak_str) * 7;
    str_x = x - str_x;
    draw_text_fixed_pitch(ot, str_x, y + 16, peak_str, 7, 1);
    font_set_tint(menu_palette_color_gtmain(6, half_alpha));
    draw_text_fixed_pitch(ot, x, y + 16, str, 7, 1);
    font_set_face(2);
    draw_text_fixed_pitch(ot, str_x - crt_strlen(val_str) * 8, y + 9, val_str, 8, 2);
}
#endif
