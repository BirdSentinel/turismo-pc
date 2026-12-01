/* Ordering-table pool: the last tag of one of the two tables. */
#include "ordering_table.h"

extern struct OtPool g_boot_ot_pool_state;

u_long *ot_pool_tail(int idx)
{
    return g_boot_ot_pool_state.ot[idx] + g_boot_ot_pool_state.limit - 1;
}
