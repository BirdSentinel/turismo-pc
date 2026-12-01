/* Unlinks a node from the ordering-table pool and returns its length to the pool. */
#include "ot_pool.h"

void gtmenu_ot_remove(struct OtNode *node)
{
    struct OtNode *prev;
    struct OtNode *next;

    g_gtmenu_ot_pool.used -= node->len;
    prev = node->prev;
    next = node->next;
    if (prev == 0) {
        g_gtmenu_ot_pool.head = next;
    } else {
        prev->next = next;
    }
    if (next != 0) {
        next->prev = prev;
    }
    gtmenu_ot_assign_slices();
}
