/* Tune setting screen entry: resets the setting adjuster. */
extern int g_gtmain_active_slider_menu;
void setting_slider_reset();

int tune_setting_init(void)
{
    setting_slider_reset((int)&g_gtmain_active_slider_menu);
    return 0;
}
