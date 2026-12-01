/* Gives each layer of the draw list its run of entries in both frame
   buffers' ordering tables, in list order. */

#include "ot_layer.h"

extern OtPool g_gtend_ot_pool_state;

void ot_pool_assign_buffers(void)
{
    unsigned long *ot0 = g_gtend_ot_pool_state.ot_buf[0];
    OtLayer *layer = g_gtend_ot_pool_state.head;
    unsigned long *ot1 = g_gtend_ot_pool_state.ot_buf[1];

    while (layer != 0) {
        layer->ot = ot0;
        layer->ot_buf[0] = ot0;
        ot0 += layer->ot_len;
        layer->ot_buf[1] = ot1;
        ot1 += layer->ot_len;
        layer = layer->next;
    }
}
