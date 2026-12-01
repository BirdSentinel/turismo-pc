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


int tim_upload_block(TimBlock *block, int xy, int wh)
{
    RECT rect;

    if (xy == -1) {
        xy = block->x;
        xy |= block->y << 16;
    }
    if (wh == -1) {
        wh = block->w;
        wh |= block->h << 16;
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
