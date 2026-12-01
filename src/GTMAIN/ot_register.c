/* Ordering-table pool: links a node in by priority if its slice still fits, then rebuilds the pool. */
#include "ordering_table.h"

extern struct OtPool g_gtmain_ot_pool_state;
void ot_pool_rebuild();

int ot_register(struct OtNode *node)
{
    int inserted;
    struct OtNode *prev;
    unsigned int used;
    int len;
    struct OtNode *next;
    int prio;

    /* kept: the plain form compiles differently; cause not established */
    unsigned char *counter = (unsigned char *)&g_gtmain_ot_pool_state.used;
    unsigned int total = *(unsigned int *)counter + node->len;

    counter += 4;
    if (*(unsigned int *)counter < total) {
        inserted = 0;
    } else {
        unsigned char *field;

        prev = 0;
        field = (unsigned char *)&g_gtmain_ot_pool_state.used;
        used = *(unsigned int *)field;
        len = node->len;
        *(unsigned int *)field = used + len;
        field -= 12;
        next = *(struct OtNode **)field;
        if (next != 0) {
            prio = node->prio;
            do {
                struct OtNode *after;
                if (prio < next->prio) {
                    break;
                }
                after = next->next;
                prev = next;
                next = after;
            } while (next != 0);
        }
        if (prev == 0) {
            g_gtmain_ot_pool_state.head = node;
        } else {
            prev->next = node;
        }
        if (next != 0) {
            next->prev = node;
        }
        node->prev = prev;
        node->next = next;
        ot_pool_rebuild();
        inserted = 1;
    }
    return inserted;
}
