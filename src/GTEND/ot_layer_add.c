/* Draw list: insert a layer by priority and share out the tables again;
   0 when its entries would not fit. */
#include "ot_layer.h"

extern OtPool g_gtend_ot_pool_state;
void ot_pool_assign_buffers();

int ot_layer_add(OtLayer *layer)
{
    int added;
    OtLayer *prev;
    OtLayer *next;
    /* kept: the plain form compiles differently; cause not established */
    unsigned int *p = &g_gtend_ot_pool_state.used;
    unsigned int total = *p + layer->ot_len;

    p++;
    if (*p < total) {
        added = 0;
    } else {
        unsigned int *used;

        prev = 0;
        used = &g_gtend_ot_pool_state.used;
        *used += layer->ot_len;
        used -= 3;
        for (next = *(OtLayer **)used; next != 0; next = next->next) {
            if (layer->priority < next->priority) {
                break;
            }
            prev = next;
        }
        if (prev == 0) {
            g_gtend_ot_pool_state.head = layer;
        } else {
            prev->next = layer;
        }
        if (next != 0) {
            next->prev = layer;
        }
        layer->prev = prev;
        layer->next = next;
        ot_pool_assign_buffers();
        added = 1;
    }
    return added;
}
