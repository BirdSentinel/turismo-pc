#include "menu_scroll.h"
extern char g_gtmain_pit_scroll_menu[];
extern char *g_gtmain_pit_menu_help_texts;
extern int g_gtmain_tune_submenu_state;
void scroll_menu_draw();
void tune_help_text_draw();
void draw_car_course_names(int ot, int x, int y, int shade);
void choice_draw();

extern char g_gtmain_menu_exit_screen_desc[];
extern char g_gtmain_entry_grid_screen_desc[];
extern char *g_gtmain_menu_runner_ptr;
extern int g_gtmain_pit_menu_status;
void apply_player_transmission();
int menu_stack_push();
void menu_set_fade_speed();
void menu_play_sfx_gtmain();
void menu_bgm_poll();
void choice_open_first();
void choice_open_second();
int choice_input();
void draw_car_course_names();

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_tune_transmission[];
extern char g_gtmain_str_tune_at[];
extern char g_gtmain_str_tune_mt[];
extern char g_gtmain_str_start_qualify_prompt[];
extern char g_gtmain_str_pit_choice_yes[];
extern char g_gtmain_str_pit_choice_no[];
extern char g_gtmain_str_skip_qualify_prompt[];
extern char g_gtmain_str_tune_file_title[];
#else
extern char k_gtmain_str_transmission[];
extern char k_gtmain_str_gearbox_at[];
extern char k_gtmain_str_gearbox_mt[];
extern char k_gtmain_str_confirm_start_qualify[];
extern char k_gtmain_str_yes[];
extern char k_gtmain_str_no[];
extern char k_gtmain_str_confirm_skip_qualify[];
extern char k_gtmain_jp_machine_setting_title[];
#endif
int tune_file_input(void);
int tune_file_draw(int, int, int, int, int);
int tune_file_init(void);
int menu_screen_noop(void);

struct MenuChoice {
    char *text[3];
    signed char cursor;
    signed char timer;
};

#if defined(VERSION_US) || defined(VERSION_EU)
struct MenuChoice g_gtmain_pit_choice_transmission = { { g_gtmain_str_tune_transmission, g_gtmain_str_tune_at, g_gtmain_str_tune_mt } };
struct MenuChoice g_gtmain_pit_choice_start_confirm = { { g_gtmain_str_start_qualify_prompt, g_gtmain_str_pit_choice_yes, g_gtmain_str_pit_choice_no } };
struct MenuChoice g_gtmain_pit_choice_exit_confirm = { { g_gtmain_str_skip_qualify_prompt, g_gtmain_str_pit_choice_yes, g_gtmain_str_pit_choice_no } };
#else
struct MenuChoice g_gtmain_pit_choice_transmission = { { k_gtmain_str_transmission, k_gtmain_str_gearbox_at, k_gtmain_str_gearbox_mt } };
struct MenuChoice g_gtmain_pit_choice_start_confirm = { { k_gtmain_str_confirm_start_qualify, k_gtmain_str_yes, k_gtmain_str_no } };
struct MenuChoice g_gtmain_pit_choice_exit_confirm = { { k_gtmain_str_confirm_skip_qualify, k_gtmain_str_yes, k_gtmain_str_no } };
#endif

struct MenuScreen {
    int flags;
    char *title;
    int (*update)();
    int (*draw)();
    int (*init)();
    int (*resume)();
    int screen_id;
};

struct MenuScreen g_gtmain_tune_file_screen_desc = {
    0x200,
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_str_tune_file_title,
#else
    k_gtmain_jp_machine_setting_title,
#endif
    tune_file_input,
    tune_file_draw,
    tune_file_init,
    menu_screen_noop,
    11,
};

int tune_pit_input(void)
{
    char *p = g_gtmain_menu_runner_ptr;
    int ret;
    int r;

    menu_bgm_poll();
    ret = 0;
    if (*p != 0) {
        menu_set_fade_speed(1);
        switch (*(char *)&g_gtmain_tune_submenu_state) {
        case 2:
        case 3:
            r = choice_input(&g_gtmain_pit_choice_transmission, p + 2);
            if (r == -2) {
                menu_play_sfx_gtmain(3);
                *(char *)&g_gtmain_tune_submenu_state = 0;
            } else if (r != -1) {
                menu_play_sfx_gtmain(4);
                apply_player_transmission(r);
                if (*(char *)&g_gtmain_tune_submenu_state == 2) {
                    *(char *)&g_gtmain_pit_menu_status = 1;
                    menu_stack_push(g_gtmain_menu_exit_screen_desc);
                    ret = 3;
                } else {
                    *(char *)&g_gtmain_pit_menu_status = 0;
                    ret = 1;
                }
            }
            break;
        case 4:
            r = choice_input(&g_gtmain_pit_choice_exit_confirm, p + 2);
            if (r == -2) {
                menu_play_sfx_gtmain(3);
                *(char *)&g_gtmain_tune_submenu_state = 0;
            } else if (r != -1) {
                if (r == 0) {
                    *(char *)&g_gtmain_pit_menu_status = -1;
                    menu_play_sfx_gtmain(4);
                    menu_stack_push(g_gtmain_menu_exit_screen_desc);
                    ret = 3;
                } else {
                    *(char *)&g_gtmain_tune_submenu_state = 0;
                    menu_play_sfx_gtmain(5);
                }
            }
            break;
        case 1:
            r = choice_input(&g_gtmain_pit_choice_start_confirm, p + 2);
            if (r == -2) {
                menu_play_sfx_gtmain(3);
                *(char *)&g_gtmain_tune_submenu_state = 0;
            } else if (r != -1) {
                if (r != 0) {
                    *(char *)&g_gtmain_tune_submenu_state = 0;
                    menu_play_sfx_gtmain(5);
                } else {
                    menu_play_sfx_gtmain(5);
                    choice_open_first(&g_gtmain_pit_choice_transmission);
                    *(char *)&g_gtmain_tune_submenu_state = 2;
                }
            }
            break;
        case 0:
        default:
            switch (scroll_menu_input((struct ScrollMenu *)g_gtmain_pit_scroll_menu, (unsigned short *)(p + 2))) {
#if defined(VERSION_US) || defined(VERSION_EU)
            case 2:
#else
            case 1:
#endif
                menu_play_sfx_gtmain(4);
                menu_stack_push(&g_gtmain_tune_file_screen_desc);
                ret = 3;
                break;
            case 0:
                *(char *)&g_gtmain_tune_submenu_state = 1;
                menu_play_sfx_gtmain(5);
                choice_open_second(&g_gtmain_pit_choice_start_confirm);
                break;
#if defined(VERSION_US) || defined(VERSION_EU)
            case 1:
#else
            case 2:
#endif
                menu_play_sfx_gtmain(5);
                *(char *)&g_gtmain_tune_submenu_state = 3;
                choice_open_first(&g_gtmain_pit_choice_transmission);
                break;
            case 3:
                menu_play_sfx_gtmain(4);
                menu_stack_push(g_gtmain_entry_grid_screen_desc);
                ret = 3;
                break;
            case 4:
            case -2:
                *(char *)&g_gtmain_tune_submenu_state = 4;
                menu_play_sfx_gtmain(5);
                choice_open_second(&g_gtmain_pit_choice_exit_confirm);
                break;
            }
            break;
        }
    }
    return ret;
}

int tune_pit_draw(int ot, int x, int y, int fb_y, int shade)
{
    scroll_menu_draw(ot, g_gtmain_pit_scroll_menu, x + 74, y + 80, fb_y, shade, 0, 0);
    switch (*(char *)&g_gtmain_tune_submenu_state) {
    case 1:
        choice_draw(ot, &g_gtmain_pit_choice_start_confirm, x + 160, y + 192, shade, 1, 0, 0);
        break;
    case 4:
        choice_draw(ot, &g_gtmain_pit_choice_exit_confirm, x + 160, y + 192, shade, 0, 0, 0);
        break;
    case 2:
    case 3:
        choice_draw(ot, &g_gtmain_pit_choice_transmission, x + 160, y + 192, shade, 1, 0, 0);
        break;
    default:
        tune_help_text_draw(ot, (&g_gtmain_pit_menu_help_texts)[g_gtmain_pit_scroll_menu[1]], x, y, shade);
        break;
    }
    draw_car_course_names(ot, x, y, shade);
    return 0;
}
