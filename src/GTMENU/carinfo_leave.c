/* Car-info screen: hand events back to the page handler without opening a page. */
#include "carinfo.h"

extern int g_gtmenu_active_event_handler;
void menu_default_event();

void carinfo_leave(void)
{
    carinfo_active = 0;
    g_gtmenu_active_event_handler = (int)menu_default_event;
}
