#include "menu_scroll.h"
#include "car_preview.h"
#include "gt_screen_descriptor.h"
#include "quick_menu.h"

extern signed char *g_gtmain_menu_runner_ptr;
extern char g_gtmain_race_grid_screen_desc[];
extern struct GTScreenDescriptor g_gtmain_course_ranking_screen;
extern struct GTScreenDescriptor g_gtmain_time_records_screen;
extern char g_gtmain_challenge_records_screen[];
extern char g_gtmain_menu_exit_screen_desc[];
extern char g_gtos_memcard_screen_desc[];
extern unsigned char current_course;
extern char g_gtmain_session_settings[];
extern unsigned char g_gtmain_active_event_kind;
int menu_stack_push(int);
void menu_play_sfx_gtmain(int);
void spin_quick_menu_car(void);
void quick_menu_car_preview(int, int, int);
void quick_menu_car_preview_us(int, int, int);
void quick_menu_car_preview_eu(int, int, int);
void menu_bgm_poll();
void mc_prepare_ghost_load(int, int, int, int, int);
void mc_prepare_current_replay_save(int, int);

#if defined(VERSION_US) || defined(VERSION_EU)
extern unsigned char g_gtmain_ghost_visibility_flag;
#endif

asm("\t.extern\tg_gtmain_race_grid_screen_desc, 28\n\t.extern\tg_gtmain_time_records_screen, 28\n");

#ifdef VERSION_US
#define MENU_PREVIEW_CALLBACK quick_menu_car_preview_us
#elif defined(VERSION_EU)
#define MENU_PREVIEW_CALLBACK quick_menu_car_preview_eu
#else
#define MENU_PREVIEW_CALLBACK quick_menu_car_preview
#endif

#if !defined(VERSION_US) && !defined(VERSION_EU)
void menu_bgm_poll(void);

void quick_menu_car_preview(int ot, int x, int y)
{
    menu_bgm_poll();
    draw_car_preview(ot, x + 0xa0, y + 0x88, -512, 0x208, 0, 2, 1);
}
#endif

#ifdef VERSION_EU
void quick_menu_car_preview_eu(int ot, int x, int y)
{
    menu_bgm_poll();
    draw_car_preview(ot, x + 0xa0, y + 0x88, -512, 0x208, 0, 2, 1);
}
#endif

#ifdef VERSION_US
void menu_bgm_poll();
void quick_menu_car_preview_us(int ot, int x, int y)
{
    menu_bgm_poll();
    draw_car_preview(ot, x + 0xa0, y + 0x88, -512, 0x208, 0, 2, 1);
}
#endif

int quick_menu_update(void)
{
    signed char *pad = g_gtmain_menu_runner_ptr;
    struct QuickMenuState *p = &g_gtmain_quick_menu_state;
    int ret = 0;
    int r;

    menu_bgm_poll();
    spin_quick_menu_car();
    if (pad[0] != 0) {
        p->show_car = 1;
        r = scroll_menu_input(p->menu, pad + 2);
        switch (r) {
        case -2:
            if (p->kind == 6) {
                menu_play_sfx_gtmain(6);
            } else {
                menu_play_sfx_gtmain(2);
                p->result = -1;
                menu_stack_push((int)g_gtmain_menu_exit_screen_desc);
                ret = 3;
            }
            break;
        case -1:
            break;
        default:
            switch (p->actions[r]) {
            case 0:
                menu_play_sfx_gtmain(4);
                p->result = -1;
                menu_stack_push((int)g_gtmain_menu_exit_screen_desc);
                ret = 3;
                break;
            case 3:
                p->result = 1;
                menu_play_sfx_gtmain(4);
                menu_stack_push((int)g_gtmain_menu_exit_screen_desc);
                ret = 3;
                break;
#if defined(VERSION_US) || defined(VERSION_EU)
            case 4:
                menu_play_sfx_gtmain(5);
                g_gtmain_ghost_visibility_flag ^= 1;
                break;
#endif
            case 2:
                if (p->can_replay != 0) {
                    menu_play_sfx_gtmain(4);
                    p->result = 0;
                    menu_stack_push((int)g_gtmain_menu_exit_screen_desc);
                    ret = 3;
                } else {
                    menu_play_sfx_gtmain(6);
                }
                break;
#if defined(VERSION_US) || defined(VERSION_EU)
            case 5:
#else
            case 4:
#endif
                p->show_car = 0;
                menu_play_sfx_gtmain(4);
                mc_prepare_current_replay_save((int)menu_bgm_poll, (int)MENU_PREVIEW_CALLBACK);
                menu_stack_push((int)g_gtos_memcard_screen_desc);
                ret = 3;
                break;
#if defined(VERSION_US) || defined(VERSION_EU)
            case 6:
#else
            case 5:
#endif
                p->show_car = 0;
                menu_play_sfx_gtmain(4);
                menu_stack_push((int)g_gtmain_race_grid_screen_desc);
                ret = 3;
                break;
#if defined(VERSION_US) || defined(VERSION_EU)
            case 7:
#else
            case 6:
#endif
                if (p->kind == 7 || p->kind == 9) {
                    menu_stack_push((int)&g_gtmain_time_records_screen);
                } else {
                    menu_stack_push((int)&g_gtmain_course_ranking_screen);
                }
                ret = 3;
                menu_play_sfx_gtmain(4);
                break;
#if defined(VERSION_US) || defined(VERSION_EU)
            case 9:
#else
            case 8:
#endif
                menu_play_sfx_gtmain(4);
                menu_stack_push((int)g_gtmain_challenge_records_screen);
                ret = 3;
                break;
#if defined(VERSION_US) || defined(VERSION_EU)
            case 8:
#else
            case 7:
#endif
                p->show_car = 0;
                menu_play_sfx_gtmain(4);
                mc_prepare_ghost_load((int)menu_bgm_poll, (int)MENU_PREVIEW_CALLBACK, *(unsigned char *)g_gtmain_session_settings, current_course, g_gtmain_active_event_kind);
                ret = 3;
                menu_stack_push((int)g_gtos_memcard_screen_desc);
                break;
            }
            break;
        }
    }
    return ret;
}
