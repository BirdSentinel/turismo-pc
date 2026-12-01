#include "arcade_bonus.h"

#ifdef VERSION_EU
#include "scroll_menu.h"

extern struct ScrollMenu g_gtos_2p_maker_menu_p1_eu;
extern struct ScrollMenu g_gtos_2p_maker_menu_p2_eu;
extern signed char g_gtos_eu_versus_p1_ready_flag;
extern signed char g_gtos_eu_versus_p2_ready_flag;
extern unsigned char g_gtos_eu_selected_language;
void arcade_midi_start();
void carcade_select_car_slot();
void carcade_cancel_player_load();
void carcade_cancel_all_loads();
void arcade_xa_stop();
void scroll_menu_reset_gtos();

int battle_2p_enter(void)
{
    int count;
    struct ScrollMenu *list0;
    struct ScrollMenu *list1;

    if (g_gtos_eu_selected_language == 0) {
        g_gtos_2p_maker_menu_p1_eu.items[1].flags = 8;
    }
    count = arcade_bonus_maker_count() + 6;
    list0 = &g_gtos_2p_maker_menu_p1_eu;
    list1 = &g_gtos_2p_maker_menu_p2_eu;
    list0->count = count;
    list1->count = count;
    arcade_xa_stop();
    arcade_midi_start(1);
    carcade_cancel_all_loads();
    carcade_cancel_player_load(0);
    carcade_cancel_player_load(1);
    carcade_select_car_slot(0, 0);
    carcade_select_car_slot(0, 1);
    g_gtos_eu_versus_p1_ready_flag = 0;
    g_gtos_eu_versus_p2_ready_flag = 0;
    scroll_menu_reset_gtos(list0);
    scroll_menu_reset_gtos(list1);
    return 0;
}
#endif
