#include "ot_pool.h"

void DrawOTag(u_long *ot);

void gtmenu_ot_draw(int buf_idx)
{
    u_long *ot;

    ot = gtmenu_ot_last_tag(buf_idx);
    DrawOTag(ot);
}
