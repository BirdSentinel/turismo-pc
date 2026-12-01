extern int g_gtmenu_vsync_installed;
int VSyncCallback();

int vsync_mgr_shutdown(void)
{
    int v1;

    if (g_gtmenu_vsync_installed != 0) {
        g_gtmenu_vsync_installed = 0;
        VSyncCallback(0);
        v1 = 0;
    } else {
        v1 = -1;
    }
    return v1;
}
