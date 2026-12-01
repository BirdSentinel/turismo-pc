#include <sys/types.h>
#include <stdio.h>

extern char g_gtos_root_screen[];
extern void *g_gtos_replay_theater_screen[7];
extern char g_gtos_menu_ctx_storage[];
extern char g_gtos_launch_replay_flag;
void start_replay();
void shell_load_arcade2_assets();
void root_screen_set_child();
void menu_first_screen();
int menu_run();
void music_file_init();
void cd_pause();

int replay_screen(void)
{
    root_screen_set_child(g_gtos_replay_theater_screen);
    menu_first_screen(g_gtos_menu_ctx_storage, g_gtos_root_screen);
    shell_load_arcade2_assets(1);
    music_file_init();
    cd_pause(1);
    menu_run();
    cd_pause(1);
    if (g_gtos_launch_replay_flag == 1) {
        printf("goto replay\n");
        start_replay();
    }
    return 0;
}
