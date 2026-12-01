#include "ot_pool.h"

void gtmenu_ot_set_buffers(u_long *ot0, u_long *ot1, unsigned int limit)
{
    g_gtmenu_ot_pool.head = 0;
    g_gtmenu_ot_pool.ot[0] = ot0;
    g_gtmenu_ot_pool.ot[1] = ot1;
    g_gtmenu_ot_pool.used = 0;
    g_gtmenu_ot_pool.limit = limit;
}
