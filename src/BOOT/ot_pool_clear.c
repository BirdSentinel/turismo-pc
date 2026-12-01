/* Ordering-table pool: clears one table and points every slice back at its start. */
#include "ordering_table.h"

extern struct OtPool g_boot_ot_pool_state;
void ClearOTagR();

void ot_pool_clear(int idx)
{
    struct OtNode *node;

    ClearOTagR(g_boot_ot_pool_state.ot[idx], g_boot_ot_pool_state.limit);
    for (node = g_boot_ot_pool_state.head; node != 0; node = node->next) {
        node->cur = node->ot[idx];
    }
}
