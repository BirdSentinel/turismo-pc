#ifdef VERSION_US
#include "menu_input.h"

extern struct InputState *g_gtos_us_active_input_state_ptr;
extern char k_gtos_lang_screen_empty_title_us[];
extern signed char g_gtos_lang_select_state_us[];
extern char g_gtos_lang_select_screen_us[];
extern char g_gtos_title_tile_map_eu_or_exit_us[];
extern signed char g_gtos_autoload_display_state_us;
extern char g_gtos_loc_str_autoload_base_us[];
extern unsigned char g_gtos_us_selected_language;

typedef struct { short x0, y0, x1, y1; } __attribute__((aligned(4))) Rect;

int auto_load_step(void);
int menu_push_screen(int);
int menu_palette_color(int, int);
void add_rect_f4(int, Rect *, int);
void bmp_font_select(int);
void font_set_code(int);
void bmp_font_set_color(int);
int font_string_width_gtos(int, char *);
void bmp_font_draw_string(int, int, int, char *);

int auto_load_draw(int ot, int x, int y, int unused, int fade)
{
    char *first;
    char *second;
    Rect rect;

    ot -= 32;
    bmp_font_set_color(menu_palette_color(6, fade >> 1));
    bmp_font_select(2);
    font_set_code(0);
    first = g_gtos_loc_str_autoload_base_us;
    switch (g_gtos_autoload_display_state_us) {
    case 1:
        second = first + 143;
        break;
    case 5:
        second = first + 754;
        break;
    case 2:
        second = first + 910;
        break;
    case 3:
        second = first + 933;
        break;
    default:
        second = k_gtos_lang_screen_empty_title_us;
        first = second;
        break;
    }
    bmp_font_draw_string(ot, x + 160 - (font_string_width_gtos(2, first) >> 1), y + 110, first);
    bmp_font_draw_string(ot, x + 160 - (font_string_width_gtos(2, second) >> 1), y + 134, second);
    {
        short left = x;
        short top = y;
        short right = x + 319;
        short bottom = y + 239;
        Rect corners = { left, top, right, bottom };
        rect = corners;
    }
    add_rect_f4(ot, &rect, 0);
    return 0;
}
#endif
