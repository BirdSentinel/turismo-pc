#include "menu_command.h"

extern char g_gtos_course_movie_ids_normal_jp[];
extern char g_gtos_course_list_normal_jp[];
extern char g_gtos_course_movie_ids_hifi_jp[];
extern char g_gtos_course_list_hifi_jp[];
extern char g_gtos_exit_screen[];
extern int g_gtos_menu_cmd_mode;
extern int g_gtos_menu_cmd_course;
extern int g_gtos_active_menu_ctx;
void arcade_midi_stop();
void course_movie_select();
#ifdef VERSION_US
void movie_tick_us();
#else
void course_movie_update();
#endif
void course_movie_pause();
void course_movie_stop();
int menu_push_screen();
void menu_play_sfx(int);
void course_load_preview_tim();
int menu_list_update();

int course_select_update(void)
{
    int v1;
    int v2;
    int v3;
    int v4;
    int v5;
    int v6;
    char v7;
    int v8;
    int v9;
    int v10;

    v1 = *(char *)&g_gtos_menu_cmd_mode;
    v2 = (int)g_gtos_course_list_normal_jp;
#if defined(VERSION_US) || defined(VERSION_EU)
    v3 = 36;
#else
    v3 = 35;
#endif
    v4 = (int)g_gtos_course_movie_ids_normal_jp;
    v5 = 0;
    v6 = g_gtos_active_menu_ctx;
    if (v1 == 6) {
        v2 = (int)g_gtos_course_list_hifi_jp;
#if defined(VERSION_US) || defined(VERSION_EU)
        v3 = 44;
#else
        v3 = 43;
#endif
        v4 = (int)g_gtos_course_movie_ids_hifi_jp;
    }
#ifdef VERSION_US
    movie_tick_us();
#else
    course_movie_update();
#endif
    v7 = *(char *)v6;
    if (v7 != 0) {
        v8 = menu_list_update(v2, v6 + 2);
        switch (v8) {
        case -2:
            v5 = 1;
            course_movie_pause();
            course_movie_stop();
            menu_play_sfx(2);
            break;
        case -3:
            v9 = *(char *)(v2 + 1);
            course_load_preview_tim(v3 + v9);
            v10 = v4 + v9;
            course_movie_pause();
            course_movie_select(*(unsigned char *)v10);
            break;
        default:
            v5 = 3;
            course_movie_pause();
            course_movie_stop();
            menu_play_sfx(4);
            *(char *)&g_gtos_menu_cmd_course = v8;
            g_gtos_menu_cmd.command = 1;
            menu_push_screen((int)g_gtos_exit_screen);
            arcade_midi_stop();
            break;
        case -1:
            break;
        }
    }
    return v5;
}
