#ifdef VERSION_EU
extern int g_gtmenu_eu_disp_vsync_mode;

void disp_set_vsync_mode_eu(int mode)
{
    g_gtmenu_eu_disp_vsync_mode = mode;
}
#endif
