/* Confirm dialog: close it, restoring the screen's handler and page ids, and return to its page. */
#include "menu_event.h"

extern int confirm_active;
extern short confirm_return_page;
extern unsigned short g_gtmenu_confirm_saved_item_id;
extern void (*g_gtmenu_confirm_prev_handler)(MenuEvent *);
extern void (*g_gtmenu_active_event_handler)(MenuEvent *);
extern unsigned short g_gtmenu_prev_page_id;
extern unsigned short g_gtmenu_cur_page_id;
extern unsigned short g_gtmenu_cur_page_sub_id;

void page_open_carinfo(int);

void confirm_close(void)
{
    confirm_active = 0;
    g_gtmenu_active_event_handler = g_gtmenu_confirm_prev_handler;
    g_gtmenu_prev_page_id = g_gtmenu_cur_page_id;
    g_gtmenu_cur_page_id = confirm_return_page;
    g_gtmenu_cur_page_sub_id = g_gtmenu_confirm_saved_item_id;
    page_open_carinfo(confirm_return_page);
}
