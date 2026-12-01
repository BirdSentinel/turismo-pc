#if defined(VERSION_US) || defined(VERSION_EU)
#include <sys/types.h>
#include <stdio.h>
extern char g_gtos_lang_select_state_eu[];
extern char g_gtos_lang_select_skip_flag;
#ifdef VERSION_US
extern const char k_gtos_lang_screen_empty_title_us[];
int auto_load_update(void);
int auto_load_draw(int ot, int x, int y, int unused, int fade);
int auto_load_enter(void);
int menu_screen_noop(void);
int language_select_update(void);
int language_select_draw_us(unsigned int *ot, int x, int y, int arg3, int fade);
int language_select_enter(void);
void *g_gtos_auto_load_screen[7] = {
    (void *)0x200, (void *)k_gtos_lang_screen_empty_title_us, (void *)auto_load_update, (void *)auto_load_draw,
    (void *)auto_load_enter, (void *)menu_screen_noop, (void *)0xf
};
void *g_gtos_lang_select_screen_us[7] = {
    (void *)0x200, (void *)k_gtos_lang_screen_empty_title_us, (void *)language_select_update, (void *)language_select_draw_us,
    (void *)language_select_enter, (void *)menu_screen_noop, (void *)0xf
};
#else
extern const char k_gtos_lang_screen_empty_title_eu[];
int auto_load_update(void);
int auto_load_draw(unsigned int *ot, int x, int y, int arg3, int fade);
int auto_load_enter(void);
int menu_screen_noop(void);
int language_select_update(void);
int language_select_draw_eu(unsigned int *ot, int x, int y, int arg3, int fade);
int language_select_enter(void);
void *g_gtos_auto_load_screen[7] = {
    (void *)0x200, (void *)k_gtos_lang_screen_empty_title_eu, (void *)auto_load_update, (void *)auto_load_draw,
    (void *)auto_load_enter, (void *)menu_screen_noop, (void *)0xf
};
void *g_gtos_lang_select_screen_eu[7] = {
    (void *)0x200, (void *)k_gtos_lang_screen_empty_title_eu, (void *)language_select_update, (void *)language_select_draw_eu,
    (void *)language_select_enter, (void *)menu_screen_noop, (void *)0xf
};
#endif
extern char g_gtos_root_screen_western[];
extern char g_gtos_lang_select_menu_ctx_buf[];
void language_select_load(void);
void root_screen_set_child(int);
void menu_first_screen(int, int);
int menu_run(void);
void music_file_init(void);
void cd_pause(int);

int language_select(int skip_language)
{
    g_gtos_lang_select_skip_flag = skip_language;
    root_screen_set_child((int)g_gtos_auto_load_screen);
    menu_first_screen((int)g_gtos_lang_select_menu_ctx_buf, (int)g_gtos_root_screen_western);
    language_select_load();
    music_file_init();
    cd_pause(1);
    menu_run();
    cd_pause(1);
    printf("language select : %d\n", g_gtos_lang_select_state_eu[0]);
    return g_gtos_lang_select_state_eu[0];
}
#endif
