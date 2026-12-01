#include <sys/types.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>

typedef struct {
    u_short flag, w, h, x1, y1;
    u_short vram_layout_params[5];
} VideoModeInfo;

#include "display.h"

extern VideoModeInfo k_gtos_video_mode_presets[];

void disp_init_mode(int flags)
{
    int mode = flags & 7;
    DispState *p = &g_gtos_disp_state;
    VideoModeInfo *info = &k_gtos_video_mode_presets[mode];
    int i;
    int mode_flag;

    p->mode = mode;
    mode_flag = info->flag;
    p->rect[0].x = 0;
    p->rect[0].y = 0;
    p->flag = mode_flag;
    p->rect[0].w = info->w;
    p->rect[0].h = info->h;
    p->rect[1].x = info->x1;
    p->rect[1].y = info->y1;
    p->rect[1].w = info->w;
    p->rect[1].h = info->h;
    if (flags & 0x20)
        SetVideoMode(1);

    for (i = 0; i < 2; i++) {
        SetDefDispEnv(&p->disp[i], p->rect[i].x, p->rect[i].y,
                      p->rect[i].w, p->rect[i].h);
        SetDefDrawEnv(&p->draw[i], p->rect[i].x, p->rect[i].y,
                      p->rect[i].w, p->rect[i].h);
        if (flags & 0x10)
            p->disp[i].isrgb24 = 1;
        if (flags & 8)
            p->disp[i].isinter = 1;
        if (flags & 0x20) {
#if defined(VERSION_US) || defined(VERSION_EU)
            if (mode == 7 || mode == 37)
#else
            if (mode == 6)
#endif
                p->disp[i].screen.y = 16;
            else
                p->disp[i].screen.y = 24;
        }
    }
    if (!(flags & 0x40)) {
        p->front = 0;
        p->back = 1;
    }
    p->vsync = 1;
}
