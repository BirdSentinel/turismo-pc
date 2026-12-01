#include "menu_list.h"
#include "menu_command.h"

char g_gtos_2p_car_items_p1[48] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00,
};
extern char g_gtos_2p_car_items_p2[48];
extern signed char g_gtos_car_sel_color_idx[];
extern short g_gtos_car_sel_rot_angle[];
extern signed char g_gtos_car_sel_color_count[];
extern char g_gtos_car_sel_p2_stats[];
extern signed char g_gtos_car_sel_img_slot[];
extern signed char g_gtos_car_sel_p2_img_slot;
extern char g_gtos_car_sel_p1_stats[];

struct MenuList g_gtos_2p_car_list_p1 = { 4, 0, 128, 24, 0, g_gtos_2p_car_items_p1, 0, 0, 0, 0 };
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtos_loc_strings_buf[];
char *g_gtos_handling_choice_p1[4] = {
    g_gtos_loc_strings_buf + 0x1c02, g_gtos_loc_strings_buf + 0x1c1d, g_gtos_loc_strings_buf + 0x1c13, 0,
};
char *g_gtos_gear_choice_p1[4] = {
    g_gtos_loc_strings_buf + 0x1c26, g_gtos_loc_strings_buf + 0x1c35, g_gtos_loc_strings_buf + 0x1c42, 0,
};
#else
extern char g_gtos_strings_jp[];
char *g_gtos_handling_choice_p1[4] = {
    g_gtos_strings_jp + 0x1448, g_gtos_strings_jp + 0x1460, g_gtos_strings_jp + 0x1458, 0,
};
char *g_gtos_gear_choice_p1[4] = {
    g_gtos_strings_jp + 0x1468, g_gtos_strings_jp + 0x1474, g_gtos_strings_jp + 0x1478, 0,
};
#endif

char g_gtos_2p_car_items_p2[48] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00,
};

struct MenuList g_gtos_2p_car_list_p2 = { 4, 0, 128, 24, 0, g_gtos_2p_car_items_p2, 0, 0, 0, 0 };

struct Ent;
int arcade_car_color_count(int, int);
void machine_load_image(int, int, int);
void machine_bind_banner_slot(struct Ent *, char *, int, int);
void machine_init_maker_stats(unsigned char *, int);
int machine_default_color(int, int, int);
void carcade_queue_player_load(int);
void menu_list_reset(struct MenuList *list);

void battle_2p_init_player_cars(int player)
{
    signed char count;

    switch (player) {
    case 0:
        menu_list_reset(&g_gtos_2p_car_list_p1);
        machine_init_maker_stats((unsigned char *)g_gtos_car_sel_p1_stats, g_gtos_menu_cmd.maker[0]);
        g_gtos_car_sel_img_slot[0] = 0;
        machine_load_image(g_gtos_menu_cmd.maker[0], g_gtos_2p_car_list_p1.selected, 0);
        machine_bind_banner_slot((struct Ent *)g_gtos_2p_car_items_p1, g_gtos_car_sel_p1_stats, g_gtos_2p_car_list_p1.selected, g_gtos_car_sel_img_slot[0]);
        break;
    case 1:
        menu_list_reset(&g_gtos_2p_car_list_p2);
        machine_init_maker_stats((unsigned char *)g_gtos_car_sel_p2_stats, g_gtos_menu_cmd.maker[1]);
        g_gtos_car_sel_p2_img_slot = 2;
        machine_load_image(g_gtos_menu_cmd.maker[1], g_gtos_2p_car_list_p2.selected, 2);
        machine_bind_banner_slot((struct Ent *)g_gtos_2p_car_items_p2, g_gtos_car_sel_p2_stats, g_gtos_2p_car_list_p2.selected, g_gtos_car_sel_p2_img_slot);
        break;
    }
    carcade_queue_player_load(player);
    g_gtos_car_sel_rot_angle[player] = 0xe00;
    count = arcade_car_color_count(g_gtos_menu_cmd.maker[player], 0);
    g_gtos_car_sel_color_count[player] = count;
    g_gtos_car_sel_color_idx[player] = machine_default_color(count, 0, player);
}

asm(
    "\t.globl\tg_gtos_2p_car_selected_p1\ng_gtos_2p_car_selected_p1 = g_gtos_2p_car_list_p1 + 1\n"
    "\t.globl\tg_gtos_2p_car_selected_p2\ng_gtos_2p_car_selected_p2 = g_gtos_2p_car_list_p2 + 1\n"
);
