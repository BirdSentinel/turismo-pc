#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>


void car_tex_upload_clut(unsigned char *tex, int clut, int clut_index)
{
    RECT rect;

    rect.x = (clut & 0x3f) << 4;
    rect.y = clut >> 6;
    rect.w = 0x40;
    rect.h = 4;
    DrawSync(0);
    LoadImage(&rect, (u_long *)(tex + (clut_index * 0x200 + 0x8060)));
    DrawSync(0);
}
