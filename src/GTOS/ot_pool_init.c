/* Ordering-table pool: empties the pool and gives it its two tables. */
#include "ordering_table.h"

struct OtPool g_gtos_ot_pool_state;

void ot_pool_init(u_long *ot0, u_long *ot1, unsigned int limit)
{
    g_gtos_ot_pool_state.head = 0;
    g_gtos_ot_pool_state.ot[0] = ot0;
    g_gtos_ot_pool_state.ot[1] = ot1;
    g_gtos_ot_pool_state.used = 0;
    g_gtos_ot_pool_state.limit = limit;
}
