/* Western shutdown before a program launch: events, card, pad, sound and callbacks. */
#if defined(VERSION_US) || defined(VERSION_EU)
void mc_events_close();
long StopCARD(void);
void gtos_sound_quit();
int vsync_list_stop();
void pad_wait_and_stop();
void StopCallback();
void stop_system(void)
{
    mc_events_close();
    StopCARD();
    pad_wait_and_stop();
    gtos_sound_quit();
    vsync_list_stop();
    StopCallback();
}
#endif
