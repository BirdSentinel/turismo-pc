int g_gtmenu_vsync_list_head = 0;
int g_gtmenu_vsync_installed = 0;
extern int g_gtmenu_vsync_session_frames;
extern int g_gtmenu_vsync_tick_counter;
void vsync_cb_dispatch();
void ResetGraph();
void VSyncCallback();

int vsync_mgr_init(void)
{
    if (g_gtmenu_vsync_installed != 0) {
        return -1;
    }
    g_gtmenu_vsync_installed = 1;
    g_gtmenu_vsync_session_frames = 0;
    g_gtmenu_vsync_tick_counter = 0;
    ResetGraph();
    g_gtmenu_vsync_list_head = 0;
    VSyncCallback(vsync_cb_dispatch);
    return 0;
}
