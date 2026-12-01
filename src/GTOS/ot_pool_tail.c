/* Ordering-table pool: the last tag of one of the two tables. */
#include "ordering_table.h"

struct OtPool g_gtos_ot_pool_state;

u_long *ot_pool_tail(int idx)
{
    return g_gtos_ot_pool_state.ot[idx] + g_gtos_ot_pool_state.limit - 1;
}
