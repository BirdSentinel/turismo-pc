#ifndef VERSION_US
#include "mc_request.h"

extern int g_gtmenu_eu_saveload_work_buf;
extern char g_gtmenu_eu_saveload_mc_req[];
extern int g_gtmenu_eu_saveload_prev_handler;
extern int g_gtmenu_eu_active_event_handler;
extern unsigned short g_gtmenu_eu_prev_page_id;
extern unsigned short g_gtmenu_eu_cur_page_id;
int load_menu_page(char *);
int heap_free(int);

int save_load_return_to_menu(void)
{
    mc_request_finish(g_gtmenu_eu_saveload_mc_req);
    heap_free(g_gtmenu_eu_saveload_work_buf);
    g_gtmenu_eu_active_event_handler = g_gtmenu_eu_saveload_prev_handler;
    g_gtmenu_eu_prev_page_id = g_gtmenu_eu_cur_page_id;
    g_gtmenu_eu_cur_page_id = 3;
    return load_menu_page("LOADSAVE.HTM");
}
asm("\t.rdata\n\t.align\t2\n\t.word\t0\n\t.text\n");
#endif
