/* Starts the ordering-table pool empty, over two tables of len entries each. */
struct OtNode;

struct OtPool {
    struct OtNode *head;
    int *ot[2];
    unsigned int used;
    unsigned int limit;
};

extern struct OtPool g_boot_ot_pool_state;

void ot_pool_init(int *ot0, int *ot1, int len)
{
    g_boot_ot_pool_state.head = 0;
    g_boot_ot_pool_state.ot[0] = ot0;
    g_boot_ot_pool_state.ot[1] = ot1;
    g_boot_ot_pool_state.used = 0;
    g_boot_ot_pool_state.limit = len;
}
