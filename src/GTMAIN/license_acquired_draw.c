/* Licence-acquired screen: draws the licence title, the press-a-button prompt and the spinning image. */
#include "license_acquired.h"

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_jp_str_80092A40[];
#endif
extern char *license_acquired_titles[];
extern char license_acquired_title_palettes[][2];
extern char g_gtmain_car_staging_buf_2[];
extern char g_gtmain_quick_menu_state[];
int menu_pulse_color(int);
void draw_sliding_title(int, int, int, int, int, int);
void spin_object_draw(int, int, int, int, int, int, int, unsigned short, int, unsigned short, int, int, int);
void font_set_face(int);
void font_set_mode(int);
void font_set_tint(unsigned int);
int font_string_width(int, char *);
int font_print_string(int, int, int, int);

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_press_any_button[];
#endif

int license_acquired_draw(int xbuf, int x, int y, int unused, int brightness)
{
    struct LicenseAcquiredState *state = (struct LicenseAcquiredState *)g_gtmain_quick_menu_state;
    char *title = license_acquired_titles[state->license];
    int center = 160;
    if (state->timer >= 31) {
        int offset;
        font_set_face(3);
        font_set_mode(0);
        offset = font_string_width(3, title);
        draw_sliding_title(xbuf, x - ((offset >> 1) - center), y + 64, (int)title,
                      license_acquired_title_palettes[state->license][state->title_anim_blink_parity], brightness);
    }
    if (state->timer >= 90) {
#if defined(VERSION_US) || defined(VERSION_EU)
        char *prompt = g_gtmain_str_press_any_button;
#else
        char *prompt = g_jp_str_80092A40;
#endif
        int offset;
        font_set_face(2);
        font_set_tint(menu_pulse_color(brightness >> 1));
        offset = font_string_width(2, prompt);
        font_print_string(xbuf, x - ((offset >> 1) - center), y + 204, (int)prompt);
    }
    if (state->show_image == 1) {
        spin_object_draw((int)state->spin_object, xbuf, x + 160, y + 120, 0x8000,
                      (int)g_gtmain_car_staging_buf_2, 9, 0x4018, 6, 0x7fd3, 0x122, 64, 64);
    }
    return 0;
}
