struct OtNode {
    struct OtNode *prev;
    struct OtNode *next;
    int prio;
    int len;
    int *ot[2];
    int *cur;
};

struct OtPool {
    struct OtNode *head;
    int *ot[2];
    int used;
    int limit;
};

extern struct OtPool g_gtmain_ot_pool_state;

void ot_pool_rebuild(void)
{
    int *ot0 = g_gtmain_ot_pool_state.ot[0];
    struct OtNode *cur = g_gtmain_ot_pool_state.head;
    int *ot1 = g_gtmain_ot_pool_state.ot[1];

    while (cur != 0) {
        int len = cur->len;
        cur->cur = ot0;
        cur->ot[0] = ot0;
        cur->ot[1] = ot1;
        ot0 += len;
        ot1 += cur->len;
        cur = cur->next;
    }
}
