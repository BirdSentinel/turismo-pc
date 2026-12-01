#include <sys/types.h>

u_long *ot_pool_tail();
void DrawOTag();
void ot_pool_draw_buf(int pool_index)
{
    u_long *ot;

    ot = ot_pool_tail(pool_index);
    DrawOTag(ot);
}
