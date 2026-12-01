/* Ordering-table pool: lays the nodes' slices out over both tables in list order. */
#include "ordering_table.h"

extern struct OtPool g_gtos_ot_pool_state;

void ot_pool_layout(void)
{
    u_long *ot0 = g_gtos_ot_pool_state.ot[0];
    struct OtNode *cur = g_gtos_ot_pool_state.head;
    u_long *ot1 = g_gtos_ot_pool_state.ot[1];

    while (cur != 0) {
        cur->cur = ot0;
        cur->ot[0] = ot0;
        ot0 += cur->len;
        cur->ot[1] = ot1;
        ot1 += cur->len;
        cur = cur->next;
    }
}
