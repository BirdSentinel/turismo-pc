#if defined(VERSION_US) || defined(VERSION_EU)
extern volatile int g_gtmenu_exit_flags;
extern char g_gtmenu_intl_gtos_player_state[];
void gtmenu_hw_shutdown(void);
int cd_load_file_retry(int, int, int, int);
void gtmenu_spu_state_save();
int exec_overlay_image(int);
void heap_init(void);

int gtmenu_exit_to_exe_west(void)
{
    char *exe;
    int image;

    if (g_gtmenu_exit_flags & 1) {
        exe = "gtos.exe";
    } else {
        int flags = g_gtmenu_exit_flags;

        exe = "gtos.exe";
        if (flags & 2) {
            exe = "gtmain.exe";
        }
    }
    heap_init();
    image = cd_load_file_retry((int)exe, 0, 0, 0);
    gtmenu_spu_state_save(g_gtmenu_intl_gtos_player_state);
    gtmenu_hw_shutdown();
    return exec_overlay_image(image);
}
#endif
