struct OtPoolNode {
    int f0;
    struct OtPoolNode *next;
    int pad[2];
    int arr[2];
    int cur;
};
struct OtPoolState {
    struct OtPoolNode *head;
    int arr[3];
    int ot_length;
};
extern struct OtPoolState g_gtmain_ot_pool_state;
void ClearOTagR(int, int);

void ot_clear_pool(int a0)
{
    struct OtPoolNode *p;
    ClearOTagR(g_gtmain_ot_pool_state.arr[a0], g_gtmain_ot_pool_state.ot_length);
    p = g_gtmain_ot_pool_state.head;
    while (p != 0) {
        p->cur = p->arr[a0];
        p = p->next;
    }
}
