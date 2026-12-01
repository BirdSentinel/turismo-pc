/* Uploads a car texture file's 64x256 image (at +0x60) to VRAM texture page tpage. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
void car_upload_texture(unsigned char *tex, int tpage)
{
    RECT rect;

    rect.x = (tpage & 0xf) << 6;
    rect.y = tpage >> 4 << 8;
    rect.w = 0x40;
    rect.h = 0x100;
    DrawSync(0);
    LoadImage(&rect, (u_long *)(tex + 0x60));
    DrawSync(0);
}
