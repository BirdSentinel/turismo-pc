/* Car-info screen: leave for the page it was opened from. */
#include "carinfo.h"

extern int g_gtmenu_active_event_handler;
extern short g_gtmenu_prev_page_id;
extern short g_gtmenu_cur_page_id;
void menu_default_event(void);
char *page_id_to_name(int);
void load_menu_page(char *);

void carinfo_close(void)
{
    short page = carinfo_return_page;
    short prev;

    g_gtmenu_active_event_handler = (int)menu_default_event;
    prev = g_gtmenu_cur_page_id;
    carinfo_active = 0;
    g_gtmenu_prev_page_id = prev;
    g_gtmenu_cur_page_id = page;
    g_gtmenu_prev_page_id = CARINFO_PAGE;
    load_menu_page(page_id_to_name(page));
}
