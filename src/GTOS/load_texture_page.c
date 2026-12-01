#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

void load_texture_page(u_char *data, int tpage)
{
    RECT rect;

    rect.x = (tpage & 0xf) << 6;
    rect.y = tpage >> 4 << 8;
    rect.w = 64;
    rect.h = 256;
    DrawSync(0);
    LoadImage(&rect, (u_long *)(data + 0x60));
    DrawSync(0);
}
