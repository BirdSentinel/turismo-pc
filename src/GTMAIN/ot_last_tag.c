/* Ordering tables: the last tag of table IDX, where drawing starts. */
#include <sys/types.h>

struct OtPool {
    int head;
    u_long *ot[2];
    unsigned int used;
    unsigned int limit;
};

extern struct OtPool g_gtmain_ot_pool_state;

u_long *gtmain_ot_last_tag(int idx)
{
    return g_gtmain_ot_pool_state.ot[idx] + g_gtmain_ot_pool_state.limit - 1;
}
