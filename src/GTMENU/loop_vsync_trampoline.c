extern int g_gtmenu_loop_vsync_hook;
extern int g_gtmenu_loop_vblank_count;
extern int g_gtmenu_loop_frame_ticks;

int loop_vsync_trampoline(void)
{
    int v1;
    int v2;

    v1 = g_gtmenu_loop_frame_ticks;
    v2 = g_gtmenu_loop_vsync_hook;
    g_gtmenu_loop_frame_ticks = v1 + 1;
    g_gtmenu_loop_vblank_count += 1;
    return ((int (*)())v2)();
}
