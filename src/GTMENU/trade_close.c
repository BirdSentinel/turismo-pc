#include "mc_request.h"

extern char g_gtmenu_trade_mc_req[];
extern int g_gtmenu_trade_save_buf_ptr;
extern int g_gtmenu_trade_prev_handler;
extern int g_gtmenu_active_event_handler;
extern unsigned short g_gtmenu_prev_page_id;
extern unsigned short g_gtmenu_cur_page_id;
void scroll_list_set_active_gtmenu(int);
void load_menu_page(char *);
void heap_free(int);

void trade_close(void)
{
    int handler;
    unsigned short prev;

    mc_request_finish(g_gtmenu_trade_mc_req);
    scroll_list_set_active_gtmenu(0);
    heap_free(g_gtmenu_trade_save_buf_ptr);
    handler = g_gtmenu_trade_prev_handler;
    prev = g_gtmenu_cur_page_id;
    g_gtmenu_cur_page_id = 2;
    g_gtmenu_active_event_handler = handler;
    g_gtmenu_prev_page_id = prev;
    load_menu_page("HOME.HTM");
}
