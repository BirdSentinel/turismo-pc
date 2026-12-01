#include "menu_list.h"
#include "texture_sprite.h"

typedef struct Choice Choice;

extern TextureSprite g_gtos_arcade_maker_logo_sprites[];
extern char g_gtos_arcade_car_spec_table[];
extern signed char blink_on;
extern char g_gtos_handling_choice_p1[];
extern char g_gtos_gear_choice_p1[];
extern signed char g_gtos_menu_cmd_maker_p1;
extern signed char g_gtos_car_sel_color_idx[];
extern short g_gtos_car_sel_rot_angle;
extern signed char g_gtos_car_sel_color_count;
extern char g_gtos_car_sel_p1_stats[];
extern signed char g_gtos_car_sel_step_p1;

void draw_player_car(int, int, int, int, int, int, int, int);
int menu_palette_color(int, int);
int pack_gray_rgb(int);
void draw_machine_card_overlay(int, struct Info *, int, int, int, int, int, int, int, int, int, int, int, int);
int draw_sprite();
void draw_arrow_up(int, int, int, int);
void draw_arrow_down(int, int, int, int);
int draw_text_kerned(int, int, int, int, int);
void menu_list_draw(struct Info *, int, struct MenuList *, int, int, int, int);
void choice_draw(unsigned int *, Choice *, int, int, int, int, int, int);
void bmp_font_select(int);
void font_set_code(int);
void bmp_font_set_color(unsigned int);

#ifdef VERSION_US
extern char g_gtos_us_change_color_label[];
#define CHANGE_COLOR_TEXT g_gtos_us_change_color_label
#elif defined(VERSION_EU)
extern char g_gtos_eu_change_color_label[];
#define CHANGE_COLOR_TEXT g_gtos_eu_change_color_label
#else
#define CHANGE_COLOR_TEXT "Change Color"
#endif

int machine_select_draw(int ot, int x, int y, int unused, int alpha)
{
    struct Info draw;
    TextureSprite *spr;
    int color;
    short *timer;
    int opacity;

    int mode = g_gtos_car_sel_step_p1;

    switch (mode) {
    case 1:
        menu_list_draw(&draw, ot, &g_gtos_machine_select_list, x + 160, y + 94, alpha, mode);
        break;
    case 2:
        menu_list_draw(&draw, ot, &g_gtos_machine_select_list, x + 160, y + 94, alpha, 0);
        choice_draw((unsigned int *)ot, (Choice *)g_gtos_handling_choice_p1, x + 160, y + 200, alpha, 1, 0, 0);
        break;
    case 3:
    default:
        menu_list_draw(&draw, ot, &g_gtos_machine_select_list, x + 160, y + 94, alpha, 0);
        choice_draw((unsigned int *)ot, (Choice *)g_gtos_gear_choice_p1, x + 160, y + 200, alpha, 0, 0, 0);
        break;
    }
    draw_machine_card_overlay(ot, &draw, (int)g_gtos_car_sel_p1_stats, 0, 1, 128, y + 118, -32,
                  y + 208, 0, -144, y + 208, 27, y + 198);
    if (draw.previous >= 0) {
        opacity = draw.prev_alpha >> 1;
        spr = &g_gtos_arcade_maker_logo_sprites[g_gtos_arcade_car_spec_table[g_gtos_menu_cmd_maker_p1 * 40 + draw.previous * 10]];
        draw_sprite((int)spr, ot, draw.prev_x - (spr->w >> 1), y + 46, opacity);
    }
    opacity = draw.alpha >> 1;
    spr = &g_gtos_arcade_maker_logo_sprites[g_gtos_arcade_car_spec_table[g_gtos_menu_cmd_maker_p1 * 40 + draw.current * 10]];
    draw_sprite((int)spr, ot, draw.x - (spr->w >> 1), y + 46, opacity);
    if (g_gtos_car_sel_step_p1 == 1) {
        color = menu_palette_color(0, alpha);
        if (g_gtos_car_sel_color_count >= 2) {
            if (blink_on != 0) {
                draw_arrow_up(ot, draw.x - 136, y + 180, color);
                draw_arrow_down(ot, draw.x - 136, y + 204, color);
            }
            bmp_font_set_color(pack_gray_rgb(alpha >> 2));
            bmp_font_select(1);
            font_set_code(0);
            draw_text_kerned(ot, draw.x - 144, y + 188, (int)CHANGE_COLOR_TEXT, 0);
        }
    }
    timer = &g_gtos_car_sel_rot_angle;
    draw_player_car(ot, draw.x, y + 148, 0, g_gtos_car_sel_color_idx[0], *timer, 570, 3);
    *timer += 10;
    if (*timer >= 4096) {
        *timer = 0;
    }
    return 0;
}
