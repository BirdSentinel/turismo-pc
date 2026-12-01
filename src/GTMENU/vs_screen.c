/* Opens the VS screen: its state, the memory-card request that reads both players' cards,
 * the VS.HTM page and the save-data buffer. */
#include "mc_request.h"
#include "vs_screen.h"

extern VsState *g_gtmenu_vs_state_ptr;
extern unsigned short g_gtmenu_prev_page_id;
extern unsigned short g_gtmenu_cur_page_id;
void *heap_alloc(int);
void crt_memset(void *, int, int);
void load_menu_page(char *);

void vs_screen_open(void)
{
    unsigned short prev;

    g_gtmenu_vs_state_ptr = heap_alloc(22200);
    crt_memset(g_gtmenu_vs_state_ptr, 0, 22200);
    g_gtmenu_vs_state_ptr->state[0] = VS_CHECK_CARD;
    g_gtmenu_vs_state_ptr->state[1] = VS_CHECK_CARD;
    mc_request_init(&g_gtmenu_vs_state_ptr->request);
    prev = g_gtmenu_cur_page_id;
    g_gtmenu_cur_page_id = 46;
    g_gtmenu_prev_page_id = prev;
    load_menu_page("VS.HTM");
    g_gtmenu_vs_save_buf_ptr = heap_alloc(0xa000);
}
