extern int g_gtos_frame_vsync_cb;
extern int g_gtos_frame_vsync_count;
extern int g_gtos_frame_total_vsyncs;

int frame_loop_vsync_cb(void)
{
    int v1;
    int v2;

    v1 = g_gtos_frame_total_vsyncs;
    v2 = g_gtos_frame_vsync_cb;
    g_gtos_frame_total_vsyncs = v1 + 1;
    g_gtos_frame_vsync_count += 1;
    return ((int (*)())v2)();
}
