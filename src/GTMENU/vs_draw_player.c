/* The VS screen's panel for one player, drawn by the player's state. */
#include "menu_box.h"
#include "vs_screen.h"

int ui_pulse_wave(int);
void vs_draw_garage(VsState *, int, int, struct MenuBox *);
void vs_draw_cursor(VsState *, int, int, struct MenuBox *, int);

#if defined(VERSION_US) || defined(VERSION_EU)
extern struct MenuBox k_gtmenu_vs_player_boxes[];
extern char *k_gtmenu_vs_mc_headings[];
extern char *k_gtmenu_vs_status_labels[];
void draw_start_choice(VsState *, int, int);
void draw_transmission_choice(VsState *, int, int, int);
int vs_draw_card_error_west();
void draw_text_centered(int, struct MenuBox *, int, unsigned int, char *);
#else
extern struct MenuBox g_gtmenu_vs_panel_bounds_jp[];
extern char *g_gtmenu_vs_mc_headings_jp[];
extern char *g_gtmenu_vs_state_labels_jp[];
void draw_start_choice(VsState *, int, int);
void draw_transmission_choice(VsState *, int, int, int);
void vs_draw_card_error(VsState *, int, int, struct MenuBox *);
void draw_text_centered(int, struct MenuBox *, int, unsigned int, char *);
#endif

void vs_draw_player(VsState *vs, int player, int ot)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    struct MenuBox *bounds = &k_gtmenu_vs_player_boxes[player];
#else
    struct MenuBox *bounds = &g_gtmenu_vs_panel_bounds_jp[player];
#endif
    int y = bounds->top;
    int brightness = ui_pulse_wave(vs->frame << 3);
    int state = vs->state[player];
    int steady = 0;

    switch (state) {
    case VS_TO_COURSE:
#if defined(VERSION_US) || defined(VERSION_EU)
        draw_start_choice(vs, player, ot);
#else
        draw_start_choice(vs, player, ot);
#endif
    case VS_CHOSEN:
        steady = 1;
    case VS_CHOOSE_GEAR:
#if defined(VERSION_US) || defined(VERSION_EU)
        draw_transmission_choice(vs, player, ot, steady);
#else
        draw_transmission_choice(vs, player, ot, steady);
#endif
        brightness = 256;
    case VS_CHOOSE_CAR:
        vs_draw_garage(vs, player, ot, bounds);
        vs_draw_cursor(vs, player, ot, bounds, brightness);
        break;
    case VS_CARD_ERROR:
#if defined(VERSION_US) || defined(VERSION_EU)
        vs_draw_card_error_west(vs, player, ot, bounds);
#else
        vs_draw_card_error(vs, player, ot, bounds);
#endif
        break;
    case VS_QUIT:
    case VS_CHECK_CARD:
    case VS_READ_CARD:
    case VS_CHECK_DATA:
        if (vs->card != player) {
            brightness = 128;
        }
#if defined(VERSION_US) || defined(VERSION_EU)
        draw_text_centered(ot, bounds, y + 16, ((brightness & 0xff) << 8) | 0x00800000, k_gtmenu_vs_mc_headings[player]);
        draw_text_centered(ot, bounds, y + 64, 0x00808080, k_gtmenu_vs_status_labels[state]);
#else
        draw_text_centered(ot, bounds, y + 16, ((brightness & 0xff) << 8) | 0x00800000, g_gtmenu_vs_mc_headings_jp[player]);
        draw_text_centered(ot, bounds, y + 64, 0x00808080, g_gtmenu_vs_state_labels_jp[state]);
#endif
        break;
    }
}
