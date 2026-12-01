void gtmenu_sound_quit();
void mc_events_close();
void pad_hw_shutdown();
int vsync_mgr_shutdown();
void StopCARD();
void StopCallback();

void gtmenu_hw_shutdown(void)
{
    gtmenu_sound_quit();
    mc_events_close();
    StopCARD();
    pad_hw_shutdown();
    vsync_mgr_shutdown();
    StopCallback();
}
