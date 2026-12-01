extern int g_gtos_vsync_cb_initialized;
int VSyncCallback();
int vsync_list_stop(void)
{
    int v1;

    if (g_gtos_vsync_cb_initialized != 0) {
        g_gtos_vsync_cb_initialized = 0;
        VSyncCallback(0);
        v1 = 0;
    } else {
        v1 = -1;
    }
    return v1;
}
