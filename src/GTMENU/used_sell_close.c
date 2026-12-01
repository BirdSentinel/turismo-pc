extern int g_gtmenu_used_sell_has_car;
extern int g_gtmenu_active_event_handler;
void menu_default_event();

void used_sell_close(void)
{
    g_gtmenu_used_sell_has_car = 0;
    g_gtmenu_active_event_handler = (int)menu_default_event;
}
