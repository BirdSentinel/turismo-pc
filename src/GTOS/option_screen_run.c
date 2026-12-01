#include <sys/types.h>
#include <stdio.h>
extern char g_gtos_root_screen[];
extern char g_gtos_options_screen[];
extern char g_gtos_menu_ctx_storage[];
void shell_load_arcade2_assets();
void root_screen_set_child();
void menu_first_screen();
int menu_run();
void music_file_init();
void cd_pause();

void option_screen_run(void)
{
    printf((int)"option menu.\n");
    root_screen_set_child((int)g_gtos_options_screen);
    menu_first_screen((int)g_gtos_menu_ctx_storage, (int)g_gtos_root_screen);
    shell_load_arcade2_assets(0);
    music_file_init();
    cd_pause(1);
    menu_run();
    cd_pause(1);
}
