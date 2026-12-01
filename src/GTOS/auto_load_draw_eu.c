#ifdef VERSION_EU
#include "menu_input.h"

extern struct InputState *g_gtos_eu_active_input_state_ptr;
extern char g_gtos_lang_select_state_eu[];
extern char g_gtos_lang_select_screen_eu[];
extern char g_gtos_exit_screen_eu[];
extern char g_gtos_autoload_display_state_eu;
extern char g_gtos_eu_mc_card1_label_str[];
extern char k_gtos_lang_screen_empty_title_eu[];
extern unsigned char g_gtos_eu_selected_language;

typedef struct {
    short x0, y0, x1, y1;
} __attribute__((aligned(4))) ScreenBounds;

int auto_load_step(void);
int menu_push_screen(int);
int menu_palette_color(int, int);
void bmp_font_set_color(unsigned int);
void bmp_font_select(int);
void font_set_code(int);
int font_string_width_gtos(int, char *);
int bmp_font_draw_string();
void *add_rect_f4(unsigned int *, ScreenBounds *, unsigned int);

int auto_load_draw(unsigned int *ot, int x, int y, int draw_state, int fade)
{
    char *line1;
    char *line2;
    ScreenBounds clip, bounds;
    short right, bottom;

    ot -= 8;
    bmp_font_set_color(menu_palette_color(6, fade >> 1));
    bmp_font_select(2);
    font_set_code(0);
    line1 = g_gtos_eu_mc_card1_label_str;
    switch (g_gtos_autoload_display_state_eu) {
    case 1:
        line2 = line1 + 143;
        break;
    case 2:
        line2 = line1 + 910;
        break;
    case 3:
        line2 = line1 + 933;
        break;
    case 5:
        line2 = line1 + 754;
        break;
    default:
        line2 = k_gtos_lang_screen_empty_title_eu;
        line1 = line2;
        break;
    }
    bmp_font_draw_string(ot, x + 160 - (font_string_width_gtos(2, line1) >> 1), y + 110, line1);
    bmp_font_draw_string(ot, x + 160 - (font_string_width_gtos(2, line2) >> 1), y + 134, line2);
    right = x + 319;
    bottom = y + 239;
    bounds.x0 = x;
    bounds.y0 = y;
    bounds.x1 = right;
    bounds.y1 = bottom;
    clip = bounds;
    add_rect_f4(ot, &clip, 0);
    return 0;
}
#endif
