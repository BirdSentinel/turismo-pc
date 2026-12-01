/* Enter handler for the Machine Selection screen. */

#include "menu_list.h"

extern char machine_select_items[];
extern signed char g_gtos_menu_cmd_maker_p1;
extern signed char g_gtos_car_sel_color_idx[];
extern short g_gtos_car_sel_rot_angle;
extern signed char g_gtos_car_sel_color_count;
extern signed char g_gtos_car_sel_img_slot;
extern char g_gtos_car_sel_p1_stats[];
extern signed char g_gtos_car_sel_step_p1;
int arcade_car_color_count(int, int);
void carcade_select_car_slot(int, int);
void machine_load_image(int, int, int);
void machine_bind_banner_slot();
void machine_init_maker_stats();
int machine_default_color(int, int, int);
void carcade_queue_player_load(int);
void carcade_cancel_all_loads(void);
void menu_list_reset(struct MenuList *list);

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtos_car_spec_sprite_idx_04;
extern char g_gtos_car_spec_sprite_idx_06;
extern unsigned char g_gtos_us_selected_language;
#endif

int machine_select_enter(void)
{
    signed char *car;

#if defined(VERSION_US) || defined(VERSION_EU)
    if (g_gtos_us_selected_language == 0) {
        g_gtos_car_spec_sprite_idx_04 = 12;
        g_gtos_car_spec_sprite_idx_06 = 12;
    }
#endif
    car = &g_gtos_menu_cmd_maker_p1;
    g_gtos_car_sel_step_p1 = 1;
    g_gtos_car_sel_color_count = arcade_car_color_count(*car, 0);
    g_gtos_car_sel_color_idx[0] = machine_default_color(g_gtos_car_sel_color_count, 0, 0);
    g_gtos_car_sel_rot_angle = 0xe00;
    menu_list_reset(&g_gtos_machine_select_list);
    machine_init_maker_stats(g_gtos_car_sel_p1_stats, *car);
    g_gtos_car_sel_img_slot = 0;
    machine_load_image(*car, g_gtos_machine_select_list.selected, 0);
    machine_bind_banner_slot(machine_select_items, g_gtos_car_sel_p1_stats, g_gtos_machine_select_list.selected, 0);
    carcade_cancel_all_loads();
    carcade_queue_player_load(0);
    carcade_select_car_slot(0, 0);
    return 0;
}
