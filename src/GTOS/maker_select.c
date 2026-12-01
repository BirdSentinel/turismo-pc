/* Maker Selection screen: per-frame handler, and the model list Machine Selection shows. */

#include "menu_list.h"

extern unsigned char k_gtos_arcade_maker_car_counts[];
extern char g_gtos_maker_scroll_menu_jp[];
extern char g_gtos_machine_select_screen[];
extern char *g_gtos_active_menu_ctx;
extern signed char g_gtos_menu_cmd_maker_p1;
int machine_select_items[12] = { 1, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0 };
struct MenuList g_gtos_machine_select_list = { 4, 0, 256, 48, 0, (char *)machine_select_items, 0, 0, 0, 0 };

void arcade_midi_stop(void);
void menu_push_screen(char *);
void menu_play_sfx(int);
int scroll_menu_poll(char *, char *);

int maker_select_update(void)
{
    char *p = g_gtos_active_menu_ctx;
    int r = 0;

    if (*p != 0) {
        int v = scroll_menu_poll(g_gtos_maker_scroll_menu_jp, p + 2);
        if (v == -2) {
            r = 1;
            arcade_midi_stop();
            menu_play_sfx(2);
        } else if (v != -1) {
            menu_play_sfx(4);
            g_gtos_menu_cmd_maker_p1 = v;
            r = 3;
            menu_push_screen(g_gtos_machine_select_screen);
            g_gtos_machine_select_list.count = k_gtos_arcade_maker_car_counts[v];
        }
    }
    return r;
}
