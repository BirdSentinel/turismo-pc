#include "arcade_bonus.h"

#if defined(VERSION_US) || defined(VERSION_EU)
char g_gtos_2p_maker_menu_p1[16] = {
    0x0a, 0x00, 0x03, 0x7f, 0x30, 0x5d, 0x07, 0x80, 0x00, 0x12, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
};
char g_gtos_2p_maker_menu_p2[24] = {
    0x0a, 0x00, 0x03, 0x7f, 0x30, 0x5d, 0x07, 0x80, 0x00, 0x12, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xc0, 0x01, 0x00, 0x00, 0xc0, 0x01, 0x80, 0x00,
};
#else
extern char g_gtos_2p_maker_menu_p1[];
extern char g_gtos_2p_maker_menu_p2[];
#endif
extern signed char g_gtos_car_sel_step_p1;
extern signed char g_gtos_car_sel_step_p2;
void arcade_midi_start();
void carcade_select_car_slot();
void carcade_cancel_player_load();
void carcade_cancel_all_loads();
void arcade_xa_stop();
void scroll_menu_reset_gtos();

int battle_2p_enter(void)
{
    int count;
    char *list0;
    char *list1;

    count = arcade_bonus_maker_count() + 6;
    list0 = g_gtos_2p_maker_menu_p1;
    list1 = g_gtos_2p_maker_menu_p2;
    *list0 = count;
    *list1 = count;
    arcade_xa_stop();
    arcade_midi_start(1);
    carcade_cancel_all_loads();
    carcade_cancel_player_load(0);
    carcade_cancel_player_load(1);
    carcade_select_car_slot(0, 0);
    carcade_select_car_slot(0, 1);
    g_gtos_car_sel_step_p1 = 0;
    g_gtos_car_sel_step_p2 = 0;
    scroll_menu_reset_gtos(list0);
    scroll_menu_reset_gtos(list1);
    return 0;
}
