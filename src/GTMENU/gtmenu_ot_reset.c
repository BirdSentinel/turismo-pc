#include "ot_pool.h"

u_long *ClearOTagR(u_long *ot, int n);

void gtmenu_ot_reset(int idx)
{
    struct OtNode *cur;

    ClearOTagR(g_gtmenu_ot_pool.ot[idx], g_gtmenu_ot_pool.limit);
    for (cur = g_gtmenu_ot_pool.head; cur != 0; cur = cur->next) {
        cur->cur = cur->ot[idx];
    }
}
