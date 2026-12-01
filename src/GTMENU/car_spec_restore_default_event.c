extern int g_gtmenu_active_event_handler;
void menu_default_event();

void car_spec_restore_default_event(void)
{
    g_gtmenu_active_event_handler = (int)menu_default_event;
}
