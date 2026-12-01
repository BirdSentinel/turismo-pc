#include "arcade_unlock.h"

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_gtos_course_movie_ids_normal_jp[];
extern char g_gtos_course_unlock_flags_jp[];
extern char g_gtos_course_list_normal_jp[];
extern char g_gtos_course_movie_ids_hifi_jp[];
extern char g_gtos_course_list_hifi_jp[];
extern int g_gtos_menu_cmd_mode;
void course_movie_init();
void course_movie_select();
void course_load_preview_tim();
void menu_list_reset();

int course_select_enter(void)
{
    int v1;
    int v2;
    int v3;
    int v4;
    int v5;

    v1 = 4;
    v2 = (int)g_gtos_course_unlock_flags_jp;
    do {
        if (arcade_entry_unlocked(v1) != 0) {
            v3 = *(unsigned char *)v2 & 0x3f;
        } else {
            v3 = *(unsigned char *)v2 | 0x40;
        }
        *(char *)v2 = v3;
        ++v1;
        v2 += 0xc;
    } while ((unsigned char)(v1 < 8) != 0);
    course_movie_init();
    v4 = *(char *)&g_gtos_menu_cmd_mode;
    if (v4 == 6) {
        menu_list_reset((int)(char *)&g_gtos_course_list_hifi_jp);
        course_load_preview_tim(0x2b);
        v5 = *(unsigned char *)&g_gtos_course_movie_ids_hifi_jp;
    } else {
        menu_list_reset((int)(char *)&g_gtos_course_list_normal_jp);
        course_load_preview_tim(0x23);
        v5 = *(unsigned char *)&g_gtos_course_movie_ids_normal_jp;
    }
    course_movie_select(v5);
    return 0;
}
#endif
