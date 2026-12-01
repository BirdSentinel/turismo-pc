extern int g_gtend_vsync_cb_initialized;
void VSyncCallback();
int vsync_list_shutdown(void)
{
    int v1;

    if (g_gtend_vsync_cb_initialized != 0) {
        g_gtend_vsync_cb_initialized = 0;
        VSyncCallback(0);
        v1 = 0;
    } else {
        v1 = -1;
    }
    return v1;
}
