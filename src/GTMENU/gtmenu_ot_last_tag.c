#include "ot_pool.h"

u_long *gtmenu_ot_last_tag(int idx)
{
    return g_gtmenu_ot_pool.ot[idx] + g_gtmenu_ot_pool.limit - 1;
}
