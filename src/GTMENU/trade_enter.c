extern int g_gtmenu_trade_prev_handler;
extern int g_gtmenu_active_event_handler;
void trade_event(int arg0);
void trade_open();

void trade_enter(void)
{
    int v1;

    v1 = *(int *)(char *)&g_gtmenu_active_event_handler;
    *(int *)(char *)&g_gtmenu_active_event_handler = (int)trade_event;
    g_gtmenu_trade_prev_handler = v1;
    trade_open();
}
