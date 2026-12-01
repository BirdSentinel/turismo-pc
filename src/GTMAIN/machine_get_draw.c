#include "machine_get.h"

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_jp_str_80092A40[];
#endif
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_jp_str_80092910[];
extern char g_jp_str_80092924[];
extern char g_jp_str_80092AC0[];
extern char g_jp_str_80092AD8[];
#endif
extern char k_gtmain_machine_get_flash_colors[];
int menu_palette_color_gtmain();
int menu_gray_color();
int menu_pulse_color();
void font_set_face();
void font_set_mode();
void font_set_tint();
int font_string_width();
int font_print_string();

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_loc_string_block[];
extern char g_gtmain_str_press_any_button[];
#endif

#if defined(VERSION_US)
#elif defined(VERSION_EU)
#else
#endif
int machine_get_draw(int x, int y, int z, int unused, int time)
{
    int t;
    char *headline;
    char *subtitle;
    char *prompt;
    MachineGetState **gp;
    int w1;
    int w2;
    int w3;

#if defined(VERSION_US) || defined(VERSION_EU)
    headline = g_gtmain_loc_string_block + 0x9ae;
    subtitle = headline + 28;
#else
    headline = g_jp_str_80092AC0;
    subtitle = g_jp_str_80092AD8;
#endif
    gp = &machine_get_state;
    if ((*gp)->bonus_item == 1) {
#if defined(VERSION_US) || defined(VERSION_EU)
        headline -= 566;
        subtitle -= 567;
#else
        headline = g_jp_str_80092910;
        subtitle = g_jp_str_80092924;
#endif
    }
    font_set_face(3);
    font_set_mode(0);
    t = time >> 1;
    font_set_tint(menu_palette_color_gtmain(k_gtmain_machine_get_flash_colors[(*gp)->flash], t));
    w1 = (font_string_width(3, headline) >> 1) - 160;
    font_print_string(x, y - w1, z + 96, headline);
    font_set_face(2);
    font_set_tint(menu_gray_color(t));
    w2 = (font_string_width(2, subtitle) >> 1) - 160;
    font_print_string(x, y - w2, z + 124, subtitle);
    if ((*gp)->frames >= 60) {
        font_set_face(2);
        font_set_tint(menu_pulse_color(t));
#if defined(VERSION_US) || defined(VERSION_EU)
        prompt = g_gtmain_str_press_any_button;
#else
        prompt = g_jp_str_80092A40;
#endif
        w3 = (font_string_width(2, prompt) >> 1) - 160;
        font_print_string(x, y - w3, z + 204, prompt);
    }
    return 0;
}
