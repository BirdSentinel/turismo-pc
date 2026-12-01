#ifndef VERSION_EU
extern char g_gtmain_menu_xa_bgm_active[];
extern char g_gtmain_menu_root_ctx[];
void race_menu_loop_setup();
void menu_context_init_gtmain();
#ifdef VERSION_US
int run_frame_loop_us();
#else
int run_frame_loop();
#endif

int race_menu_run_loop(void)
{
    int loop_ctx[10];

    *(char *)&g_gtmain_menu_xa_bgm_active = 0;
    race_menu_loop_setup((int)&loop_ctx);
    menu_context_init_gtmain((int)g_gtmain_menu_root_ctx);
#ifdef VERSION_US
    return 0 - (unsigned char)((run_frame_loop_us((int)&loop_ctx) ^ 2) == 0);
#else
    return 0 - (unsigned char)((run_frame_loop((int)&loop_ctx) ^ 2) == 0);
#endif
}
#endif
