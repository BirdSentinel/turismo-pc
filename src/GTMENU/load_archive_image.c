/* Unpacks one archive entry into a stack buffer and loads it into a VRAM rectangle. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

int decompress_archive_entry();

void load_archive_image(int archive, int index, int x, int y, int w, int h)
{
    RECT r;
    u_long buf[0x2000];

    decompress_archive_entry(archive, index, buf, sizeof buf);
    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    LoadImage(&r, buf);
    DrawSync(0);
}
