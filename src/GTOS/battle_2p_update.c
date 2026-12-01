#include "menu_list.h"

extern char *g_gtos_active_menu_ctx;
extern char g_gtos_2p_maker_menu_p1[];
extern char g_gtos_2p_maker_menu_p2[];
extern char g_gtos_2p_car_items_p1[];
extern struct MenuList g_gtos_2p_car_list_p1;
extern char g_gtos_handling_choice_p1[];
extern char g_gtos_gear_choice_p1[];
extern char g_gtos_2p_car_items_p2[];
extern struct MenuList g_gtos_2p_car_list_p2;
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtos_loc_strings_buf[];
char *g_gtos_handling_choice_p2[4] = {
    g_gtos_loc_strings_buf + 0x1c02, g_gtos_loc_strings_buf + 0x1c1d, g_gtos_loc_strings_buf + 0x1c13, 0,
};
char *g_gtos_gear_choice_p2[4] = {
    g_gtos_loc_strings_buf + 0x1c26, g_gtos_loc_strings_buf + 0x1c35, g_gtos_loc_strings_buf + 0x1c42, 0,
};
#else
extern char g_gtos_strings_jp[];
char *g_gtos_handling_choice_p2[4] = {
    g_gtos_strings_jp + 0x1448, g_gtos_strings_jp + 0x1460, g_gtos_strings_jp + 0x1458, 0,
};
char *g_gtos_gear_choice_p2[4] = {
    g_gtos_strings_jp + 0x1468, g_gtos_strings_jp + 0x1474, g_gtos_strings_jp + 0x1478, 0,
};
#endif
extern char g_gtos_course_select_screen[];
extern char g_gtos_car_sel_p1_stats[];
extern char g_gtos_car_sel_p2_stats[];
extern signed char g_gtos_car_sel_step_p1;
extern signed char g_gtos_car_sel_step_p2;
void arcade_cursor_anim_tick(void);
int battle_2p_update_player(int, char *, char *, char *, char *, char *, char *, char *);
void menu_play_sfx(int);
void carcade_cancel_all_loads(void);
void carcade_cancel_player_load(int);
void arcade_midi_stop(void);
void menu_push_screen(char *);

int battle_2p_update(void)
{
    char *p = g_gtos_active_menu_ctx;
    int r = 0;

    arcade_cursor_anim_tick();
    if (*p != 0) {
        int r0 = battle_2p_update_player(0, p + 2, g_gtos_2p_maker_menu_p1, (char *)&g_gtos_2p_car_list_p1, g_gtos_2p_car_items_p1, g_gtos_car_sel_p1_stats, g_gtos_handling_choice_p1, g_gtos_gear_choice_p1);
        int r1 = battle_2p_update_player(1, p + 76, g_gtos_2p_maker_menu_p2, (char *)&g_gtos_2p_car_list_p2, g_gtos_2p_car_items_p2, g_gtos_car_sel_p2_stats, g_gtos_handling_choice_p2, g_gtos_gear_choice_p2);
        if ((r0 < 0) | (r1 < 0)) {
            menu_play_sfx(2);
            carcade_cancel_all_loads();
            carcade_cancel_player_load(0);
            carcade_cancel_player_load(1);
            arcade_midi_stop();
            r = 1;
        }
        if ((r0 > 0) & (r1 > 0)) {
            menu_play_sfx(4);
            menu_push_screen(g_gtos_course_select_screen);
            g_gtos_car_sel_step_p1 = 3;
            g_gtos_car_sel_step_p2 = 3;
            r = 3;
        }
    }
    return r;
}
