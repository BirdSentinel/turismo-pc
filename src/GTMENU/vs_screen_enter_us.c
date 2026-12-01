#ifdef VERSION_US
#include "vs_screen.h"

extern int g_gtmenu_us_vs_prev_handler;
extern int g_gtmenu_us_active_event_handler;
void vs_screen_event_us(int arg0);
void scroll_list_set_active_gtmenu();
void set_pad2_enabled();

void vs_screen_enter_us(void)
{
    int v1;

    set_pad2_enabled(1);
    v1 = (int)(char *)&g_gtmenu_us_active_event_handler;
    g_gtmenu_us_vs_prev_handler = *(int *)v1;
    scroll_list_set_active_gtmenu(1);
    *(int *)v1 = (int)vs_screen_event_us;
    vs_screen_open();
}
#endif
