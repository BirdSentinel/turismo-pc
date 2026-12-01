typedef struct Node {
    struct Node *prev;
    struct Node *next;
    int prio;
    int count;
    int *p[2];
    int *cur;
} Node;
typedef struct {
    Node *head;
    int *b[2];
    int used;
    int limit;
} EntryList;
EntryList g_gtend_ot_pool_state;
void ClearOTagR(int *, int);

void ot_pool_clear(int a0)
{
    Node *p;

    ClearOTagR(g_gtend_ot_pool_state.b[a0], g_gtend_ot_pool_state.limit);
    p = g_gtend_ot_pool_state.head;
    while (p != 0) {
        p->cur = p->p[a0];
        p = p->next;
    }
}

int *ot_pool_tail(int buf_index)
{
    return g_gtend_ot_pool_state.b[buf_index] + g_gtend_ot_pool_state.limit - 1;
}
