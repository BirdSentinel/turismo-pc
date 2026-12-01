#include "mc_request.h"

extern char g_gtmenu_trade_input_delay[];
extern char g_gtmenu_trade_mc_req[];
extern int g_gtmenu_trade_save_buf_ptr;
extern unsigned short g_gtmenu_prev_page_id;
extern unsigned short g_gtmenu_cur_page_id;
void trade_set_page(int);
void scroll_list_set_active_gtmenu(int);
void upload_kanji_vram(void);
int heap_alloc();
void crt_memset(void *, int, int);

void trade_open(void)
{
    unsigned short prev;

    crt_memset(g_gtmenu_trade_input_delay, 0, 0x70);
    mc_request_init(g_gtmenu_trade_mc_req);
    prev = g_gtmenu_cur_page_id;
    g_gtmenu_cur_page_id = 7;
    g_gtmenu_prev_page_id = prev;
    upload_kanji_vram();
    scroll_list_set_active_gtmenu(1);
    trade_set_page(0);
    g_gtmenu_trade_save_buf_ptr = heap_alloc(0xa000);
}
