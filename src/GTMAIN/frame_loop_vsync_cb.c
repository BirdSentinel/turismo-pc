extern int g_gtmain_loop_vsync_cb;
extern int g_gtmain_loop_total_ticks;
extern int g_gtmain_loop_frame_ticks;

int frame_loop_vsync_cb(void)
{
    int v1;
    int v2;

    v1 = g_gtmain_loop_frame_ticks;
    v2 = g_gtmain_loop_vsync_cb;
    g_gtmain_loop_frame_ticks = v1 + 1;
    g_gtmain_loop_total_ticks += 1;
    return ((int (*)())v2)();
}
