/* TIM: uploads one TIM block to VRAM at xy/wh, or at the block's own rectangle for -1. */
#ifdef VERSION_EU
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

typedef struct {
    u_long bnum;
    u_short x;
    u_short y;
    u_short w;
    u_short h;
    u_long data[1];
} TimBlock;

int load_tim_block(TimBlock *block, int xy, int wh)
{
    RECT rect;

    if (xy == -1) {
        xy = block->x;
        xy |= (u_int)block->y << 16;
    }
    if (wh == -1) {
        wh = block->w;
        wh |= (u_int)block->h << 16;
    }
    rect.x = xy;
    rect.y = (u_int)xy >> 16;
    rect.w = wh;
    rect.h = (u_int)wh >> 16;
    DrawSync(0);
    LoadImage(&rect, block->data);
    DrawSync(0);
    return xy;
}
#endif
