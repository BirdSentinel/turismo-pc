extern int g_boot_disp_vsync_mode;

void disp_set_vsync(int vsync_mode)
{
    g_boot_disp_vsync_mode = vsync_mode;
}
