#if !defined(VERSION_US) && !defined(VERSION_EU)
#include "menu_list.h"

typedef struct {
    short x0, y0, x1, y1;
} __attribute__((aligned(4))) Rect;

extern char g_gtos_2p_maker_menu_p1[];
extern char g_gtos_2p_maker_menu_p2[];
extern char k_gtos_jp_select_1p_label[];
extern char k_gtos_jp_select_2p_label[];
extern struct MenuList g_gtos_2p_car_list_p1;
extern char g_gtos_handling_choice_p1[];
extern char g_gtos_gear_choice_p1[];
extern struct MenuList g_gtos_2p_car_list_p2;
extern char g_gtos_handling_choice_p2[];
extern char g_gtos_gear_choice_p2[];
extern signed char g_gtos_car_sel_color_idx[];
extern short g_gtos_car_sel_rot_angle[];
extern char g_gtos_car_sel_p2_stats[];
extern char g_gtos_car_sel_p1_stats[];
extern signed char g_gtos_car_sel_step_p1;
extern signed char g_gtos_car_sel_step_p2;

void draw_player_car(int, int, int, int, int, int, int, int);
int pack_gray_rgb(int);
void draw_machine_card_overlay(int, void *, int, int, int, int, int, int, int, int, int, int, int, int);
void scroll_menu_draw(int, void *, int, int, int, int, int, int);
void menu_list_draw(void *, int, void *, int, int, int, int);
void choice_draw(unsigned int *, void *, int, int, int, int, int, int);
void *add_draw_mode(unsigned int *, unsigned short);
void *add_rect_f4(unsigned int *, unsigned int *, unsigned int);
void bmp_font_select(int);
void font_set_code(int);
void bmp_font_set_color(unsigned int);
int font_string_width_gtos(int, char *);
void bmp_font_draw_string(int, int, int, char *);

int battle_2p_draw(int ot, int x, int y, int state, int fade)
{
    short info[8];
    Rect rect;
    int w;

    w = font_string_width_gtos(2, k_gtos_jp_select_2p_label);
    bmp_font_set_color(pack_gray_rgb(fade >> 2));
    bmp_font_select(2);
    font_set_code(0);
    bmp_font_draw_string(ot, x + 16, y + 16, k_gtos_jp_select_1p_label);
    {
        int dx = w - 303;
        bmp_font_draw_string(ot, x - dx, y + 208, k_gtos_jp_select_2p_label);
    }

    switch (g_gtos_car_sel_step_p1) {
    case 0:
        scroll_menu_draw(ot, g_gtos_2p_maker_menu_p1, x + 198, y + 34, state, fade, 0, 0);
        break;
    case 1:
        menu_list_draw(info, ot, &g_gtos_2p_car_list_p1, x + 96, y + 52, fade, 1);
        goto p1_draw;
    case 2:
        menu_list_draw(info, ot, &g_gtos_2p_car_list_p1, x + 96, y + 52, fade, 0);
        choice_draw((unsigned int *)ot, g_gtos_handling_choice_p1, x + 204, y + 86, fade, 1, 1, 0);
        goto p1_draw;
    case 24:
        choice_draw((unsigned int *)ot, g_gtos_gear_choice_p1, x + 204, y + 86, fade, 0, 1, 0);
    default:
        menu_list_draw(info, ot, &g_gtos_2p_car_list_p1, x + 96, y + 52, fade, 0);
    p1_draw:
        draw_machine_card_overlay(ot, info, (int)g_gtos_car_sel_p1_stats, 0, 0, 0, 0, 150, y + 86, 1, 54, y + 93, -76, y + 76);
        draw_player_car(ot, info[1] + 134, y + 48, 0, g_gtos_car_sel_color_idx[0], g_gtos_car_sel_rot_angle[0], 470, 6);
        g_gtos_car_sel_rot_angle[0] += 10;
        if (g_gtos_car_sel_rot_angle[0] >= 4096) {
            g_gtos_car_sel_rot_angle[0] = 0;
        }
        break;
    }

    switch (g_gtos_car_sel_step_p2) {
    case 0:
        scroll_menu_draw(ot, g_gtos_2p_maker_menu_p2, x + 122, y + 152, state, fade, 0, 0);
        break;
    case 1:
        menu_list_draw(info, ot, &g_gtos_2p_car_list_p2, x + 224, y + 188, fade, 1);
        goto p2_draw;
    case 2:
        choice_draw((unsigned int *)ot, g_gtos_handling_choice_p2, x + 116, y + 143, fade, 1, 0, 1);
        goto p2_list;
    case 24:
        choice_draw((unsigned int *)ot, g_gtos_gear_choice_p2, x + 116, y + 143, fade, 0, 0, 1);
    default:
    p2_list:
        menu_list_draw(info, ot, &g_gtos_2p_car_list_p2, x + 224, y + 188, fade, 0);
    p2_draw:
        draw_machine_card_overlay(ot, info, (int)g_gtos_car_sel_p2_stats, 1, 0, 0, 0, -102, y + 143, 1, -198, y + 150, -39, y + 144);
        draw_player_car(ot, info[1] - 134, y + 186, 1, g_gtos_car_sel_color_idx[1], g_gtos_car_sel_rot_angle[1], 470, 6);
        g_gtos_car_sel_rot_angle[1] += 10;
        if (g_gtos_car_sel_rot_angle[1] >= 4096) {
            g_gtos_car_sel_rot_angle[1] = 0;
        }
        break;
    }

    {
        short x0 = x;
        short y0 = y;
        short x1 = x + 319;
        short y1 = y + 239;
        Rect t = { x0, y0, x1, y1 };
        rect = t;
    }
    add_rect_f4((unsigned int *)(ot + 0x1000), (unsigned int *)&rect, 0x02000000);
    add_draw_mode((unsigned int *)(ot + 0x1000), 0x200);
    return 0;
}
#endif
