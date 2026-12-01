#include "ot_pool.h"

void gtmenu_ot_assign_slices(void)
{
    u_long *ot0 = g_gtmenu_ot_pool.ot[0];
    struct OtNode *cur = g_gtmenu_ot_pool.head;
    u_long *ot1 = g_gtmenu_ot_pool.ot[1];

    while (cur != 0) {
        int len = cur->len;
        cur->cur = ot0;
        cur->ot[0] = ot0;
        cur->ot[1] = ot1;
        ot0 += len;
        ot1 += cur->len;
        cur = cur->next;
    }
}
