extern char g_gtmenu_scroll_list_focused;
extern int g_gtmenu_scroll_list_prev_handler;
extern int g_gtmenu_active_event_handler;

int scroll_list_deactivate(void)
{
    int v1;

    v1 = g_gtmenu_scroll_list_prev_handler;
    *(char *)&g_gtmenu_scroll_list_focused = 0;
    g_gtmenu_active_event_handler = v1;
    return v1;
}
