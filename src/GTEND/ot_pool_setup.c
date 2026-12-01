/* Reset the ordering-table pool: no layers, the two frame buffers' tables, and
   room for `limit` entries. */

#include "ot_layer.h"

OtPool g_gtend_ot_pool_state;

void ot_pool_setup(unsigned long *ot_buf0, unsigned long *ot_buf1, unsigned int limit)
{
    g_gtend_ot_pool_state.head = 0;
    g_gtend_ot_pool_state.ot_buf[0] = ot_buf0;
    g_gtend_ot_pool_state.ot_buf[1] = ot_buf1;
    g_gtend_ot_pool_state.used = 0;
    g_gtend_ot_pool_state.limit = limit;
}
