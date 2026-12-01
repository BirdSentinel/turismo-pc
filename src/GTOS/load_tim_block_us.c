/* TIM: uploads one TIM block to VRAM at xy/wh, or at the block's own rectangle for -1. */
#ifdef VERSION_US
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

int load_tim_block(u_short *block, int xy, int wh)
{
    RECT rect;

    if (xy == -1)
        xy = block[2] | (u_long)block[3] << 16;
    if (wh == -1)
        wh = block[4] | (u_long)block[5] << 16;
    rect.y = (u_long)xy >> 16;
    rect.x = xy;
    rect.w = wh;
    rect.h = (u_long)wh >> 16;
    DrawSync(0);
    LoadImage(&rect, (u_long *)(block + 6));
    DrawSync(0);
    return xy;
}
#endif
