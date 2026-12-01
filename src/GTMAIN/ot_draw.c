#include <sys/types.h>

u_long *gtmain_ot_last_tag();
void DrawOTag();
void ot_draw(int pool_index)
{
    u_long *v1;

    v1 = gtmain_ot_last_tag(pool_index);
    DrawOTag(v1);
}
