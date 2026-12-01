extern int g_boot_vsync_inited;
void VSyncCallback();

int vsync_shutdown(void)
{
    int v1;

    if (g_boot_vsync_inited != 0) {
        g_boot_vsync_inited = 0;
        VSyncCallback(0);
        v1 = 0;
    } else {
        v1 = -1;
    }
    return v1;
}
