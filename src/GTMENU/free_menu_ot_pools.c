#include "ot_pool.h"

extern char g_gtmenu_ot_layer2_node[];
extern char g_gtmenu_ot_layer1_node[];
extern char g_gtmenu_ot_layer0_node[];
extern int g_gtmenu_ot_pool_bufs[];
void heap_free(int);

static void free_menu_ot_pools(void)
{
    int *p;

    gtmenu_ot_remove((struct OtNode *)g_gtmenu_ot_layer2_node);
    gtmenu_ot_remove((struct OtNode *)g_gtmenu_ot_layer1_node);
    gtmenu_ot_remove((struct OtNode *)g_gtmenu_ot_layer0_node);
    p = &g_gtmenu_ot_pool_bufs[4];
    __asm__("" : "=r"(p) : "0"(p));
    heap_free(p[0]);
    heap_free(p[-1]);
    heap_free(p[-3]);
    heap_free(p[-4]);
}
