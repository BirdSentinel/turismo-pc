#include "ordering_table.h"

struct OtPool g_gtos_ot_pool_state;
int ClearOTagR();

void ot_pool_clear_buf(int a0)
{
    struct OtNode *p;

    ClearOTagR(g_gtos_ot_pool_state.ot[a0], g_gtos_ot_pool_state.limit);
    p = g_gtos_ot_pool_state.head;
    while (p != 0) {
        p->cur = p->ot[a0];
        p = p->next;
    }
}

