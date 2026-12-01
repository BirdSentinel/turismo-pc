extern int g_gtmain_vsync_mgr_initialized;
void VSyncCallback();
int vsync_list_stop(void)
{
    int v1;

    if (g_gtmain_vsync_mgr_initialized != 0) {
        g_gtmain_vsync_mgr_initialized = 0;
        VSyncCallback(0);
        v1 = 0;
    } else {
        v1 = -1;
    }
    return v1;
}
