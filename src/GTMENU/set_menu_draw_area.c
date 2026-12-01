/* Menu drawing-area commands. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "menu_draw_area.h"

void add_draw_area();

void set_menu_draw_area(void *ot)
{
    union {
        RECT rect;
        int origin;
    } clip;

    clip.rect.w = 640;
    clip.origin = 0;
#ifdef VERSION_EU
    clip.rect.h = 512;
#else
    clip.rect.h = 480;
#endif
    add_draw_area(ot, &clip.rect);
}
