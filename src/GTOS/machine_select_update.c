#include "menu_list.h"

extern char *g_gtos_active_menu_ctx;
extern signed char g_gtos_menu_cmd_maker_p1;
extern signed char g_gtos_menu_cmd_model_p1;
extern signed char g_gtos_menu_cmd_model_p2;
extern unsigned char g_gtos_menu_cmd_color_p1;
extern signed char g_gtos_menu_cmd_setting_p1;
extern signed char g_gtos_menu_cmd_setting_p2;
extern signed char g_gtos_menu_cmd_gear_p1;
extern signed char g_gtos_menu_cmd_gear_p2;
extern signed char g_gtos_car_sel_color_idx[];
extern short g_gtos_car_sel_rot_angle;
extern signed char g_gtos_car_sel_color_count;
extern signed char g_gtos_car_sel_img_slot;
extern char g_gtos_car_sel_p1_stats[];
extern signed char g_gtos_car_sel_step_p1;
extern char g_gtos_course_select_screen[];
extern char machine_select_items[];
extern char g_gtos_handling_choice_p1[];
extern char g_gtos_gear_choice_p1[];
void arcade_cursor_anim_tick(void);
void carcade_poll_player_load(int);
void carcade_upload_car_step(int, int, int);
int menu_list_update(char *, char *);
void menu_play_sfx(int);
void carcade_cancel_all_loads(void);
void carcade_cancel_player_load(int);
void machine_load_image(int, int, int);
void machine_bind_banner_slot(char *, char *, int, int);
void carcade_select_car_slot(int, int);
int arcade_car_color_count(int, int);
int machine_default_color(int, int, int);
void choice_open_first_gtos(char *);
int choice_input_gtos(char *, char *);
void choice_restart_slide(char *);
void carcade_queue_player_load(int);
void menu_push_screen(char *);

int machine_select_update(void)
{
    char *p = g_gtos_active_menu_ctx;
    signed char *p_car = &g_gtos_menu_cmd_maker_p1;
    char *p_cur = &g_gtos_machine_select_list.selected;
    int r = 0;

    arcade_cursor_anim_tick();
    carcade_poll_player_load(0);
    carcade_upload_car_step(*p_car, *p_cur, 0);
    if (*p != 0) {
        signed char *p_st = &g_gtos_car_sel_step_p1;
        switch (*p_st) {
        case 1:
        {
            int v = menu_list_update(p_cur - 1, p + 2);
            switch (v) {
            case -2:
                menu_play_sfx(2);
                r = 1;
                carcade_cancel_all_loads();
                carcade_cancel_player_load(0);
                break;
            case -1:
            {
                unsigned short btn = *(unsigned short *)(p + 6);
                register int c __asm__("$17") = g_gtos_car_sel_color_idx[0];
                if (btn & 0x10) {
                    c--;
                    if (c < 0) {
                        { register int lim __asm__("$2") = g_gtos_car_sel_color_count; __asm__("" : "=r"(lim) : "0"(lim)); c = lim - 1; }
                    }
                }
                if (btn & 0x40) {
                    c++;
                    if (c >= g_gtos_car_sel_color_count) {
                        c = 0;
                    }
                }
                {
                    register signed char *p_c __asm__("$16") = g_gtos_car_sel_color_idx;
                    if (c != *p_c) {
                        menu_play_sfx(0);
                    }
                    *p_c = c;
                }
                break;
            }
            case -3:
            {
                register signed char *p_tr __asm__("$16") = &g_gtos_car_sel_img_slot;
                int car;
                int c0;
                __asm__("" : "=r"(p_tr) : "0"(p_tr));
                car = *p_cur;
                __asm__("" : "=r"(car) : "0"(car));
                c0 = *p_car;
                __asm__("" : "=r"(c0) : "0"(c0));
                *p_tr ^= 1;
                machine_load_image(c0, car, *p_tr);
                machine_bind_banner_slot(machine_select_items, g_gtos_car_sel_p1_stats, car, *p_tr);
                carcade_select_car_slot(car, 0);
                g_gtos_car_sel_color_count = arcade_car_color_count(*p_car, car);
                g_gtos_car_sel_color_idx[0] = machine_default_color(g_gtos_car_sel_color_count, car, 0);
                g_gtos_car_sel_rot_angle = 3584;
                break;
            }
            default:
                menu_play_sfx(5);
                g_gtos_menu_cmd_model_p1 = v;
                g_gtos_menu_cmd_model_p2 = v;
                g_gtos_car_sel_step_p1 = 2;
                g_gtos_menu_cmd_color_p1 = g_gtos_car_sel_color_idx[0];
                choice_open_first_gtos(g_gtos_handling_choice_p1);
                break;
            }
            break;
        }
        case 2:
        {
            int v = choice_input_gtos(g_gtos_handling_choice_p1, p + 2);
            if (v == -2) {
                menu_play_sfx(3);
                *p_st = 1;
            } else if (v != -1) {
                menu_play_sfx(5);
                g_gtos_menu_cmd_setting_p1 = v;
                g_gtos_menu_cmd_setting_p2 = v;
                *p_st = 24;
                choice_open_first_gtos(g_gtos_gear_choice_p1);
            }
            break;
        }
        case 24:
        {
            int v = choice_input_gtos(g_gtos_gear_choice_p1, p + 2);
            if (v == -2) {
                menu_play_sfx(3);
                *p_st = 2;
                choice_restart_slide(g_gtos_handling_choice_p1);
            } else if (v != -1) {
                menu_play_sfx(4);
                r = 3;
                carcade_cancel_all_loads();
                carcade_queue_player_load(0);
                carcade_select_car_slot(*p_cur, 0);
                g_gtos_menu_cmd_gear_p1 = v;
                g_gtos_menu_cmd_gear_p2 = v;
                menu_push_screen(g_gtos_course_select_screen);
            }
            break;
        }
        }
    }
    return r;
}
