extern int g_gtmenu_race_info_prev_handler;
extern int g_gtmenu_active_event_handler;

void race_info_restore_handler(void)
{
    g_gtmenu_active_event_handler = g_gtmenu_race_info_prev_handler;
}
