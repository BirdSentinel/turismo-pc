#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>


void load_car_clut(u_char *data, int clut, int index)
{
    RECT rect;

    rect.x = (clut & 0x3f) << 4;
    rect.y = clut >> 6;
    rect.w = 64;
    rect.h = 4;
    DrawSync(0);
    LoadImage(&rect, (u_long *)(data + 0x8060 + index * 0x200));
    DrawSync(0);
}
