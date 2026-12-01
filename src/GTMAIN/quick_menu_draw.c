/* Quick menu screen: the race names, the menu rows (in the Western builds with the ghost row's on/off state)
   and the car preview. */
#include "menu_scroll.h"
#include "car_preview.h"
#include "quick_menu.h"

/* Where scroll_menu_draw put each visible row: its item index (the list ends at a negative one) and position. */
struct MenuLayout {
    short scroll_off;
    signed char idx[24];
    unsigned char alpha[24];
    short x[24];
    short y[24];
    short tail_padding[3];
};

#if defined(VERSION_US) || defined(VERSION_EU)
extern short g_gtmain_us_session_options_block;
extern char g_gtmain_locale_text_bank_off_on[];
extern char g_gtmain_str_menu_ghost[];
void font_set_mode();
void font_set_face();
int menu_palette_color_gtmain();
void font_set_tint();
int font_text_width_spaced_gtos_us();
int draw_spaced_text();
#endif

void draw_race_menu_names();
void scroll_menu_draw();

asm("\t.extern\tg_gtmain_quick_menu_state, 20\n");

int quick_menu_draw(int ot, int x, int y, int state, int shade)
{
    struct MenuLayout layout;
    struct QuickMenuState *qm = &g_gtmain_quick_menu_state;
    int dy;
#if defined(VERSION_US) || defined(VERSION_EU)
    int i;
    int idx;
    char *label;
    int w;
    int ghost_action;
#endif

    draw_race_menu_names(ot, x, y, shade, qm->kind >= 3);
    dy = (scroll_menu_height(qm->menu) >> 1) - 128;
    scroll_menu_draw(ot + 4, qm->menu, x + 32, y - dy, state, shade, 1, &layout);

#if defined(VERSION_US) || defined(VERSION_EU)
    ghost_action = 4;
    i = 0;
    idx = layout.idx[0];
    if (idx >= 0) {
        unsigned char *opts = (unsigned char *)&g_gtmain_us_session_options_block;
        do {
            if (qm->actions[idx] == ghost_action) {
                label = g_gtmain_locale_text_bank_off_on + 5;
                if (opts[12] == 1) {
                    label = g_gtmain_locale_text_bank_off_on;
                }
                font_set_mode(0);
                font_set_face(2);
                font_set_tint(menu_palette_color_gtmain(6, shade >> 1));
                w = font_text_width_spaced_gtos_us(2, g_gtmain_str_menu_ghost, 1);
                draw_spaced_text(ot, layout.x[i] + w + 16, layout.y[i], label, 1);
            }
            i++;
            idx = layout.idx[i];
        } while (idx >= 0);
    }
#endif

    if (qm->show_car == 1) {
        draw_car_preview(ot + 8, x + 196, y + 136, qm->car_yaw, 520, 0, 3, 2);
    }
    return 0;
}
