#include "vs_screen.h"

extern int g_gtmenu_vs_state_ptr;
void mc_request_finish();
int heap_free();

int vs_screen_free(void)
{
    mc_request_finish(g_gtmenu_vs_state_ptr + 0x16);
    heap_free(g_gtmenu_vs_state_ptr);
    return heap_free(g_gtmenu_vs_save_buf_ptr);
}
