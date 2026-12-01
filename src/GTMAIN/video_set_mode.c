#include <sys/types.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>
#include "video.h"

typedef struct {
    unsigned short flag, w, h, x2, y2, pad[5];
} ModeInfo;
extern ModeInfo k_gtmain_video_mode_table[7];

void video_set_mode(int video_flags)
{
    int mode = video_flags & 7;
    DispState *ds = &g_gtmain_disp_state;
    ModeInfo *m = &k_gtmain_video_mode_table[mode];
    int i;
    int mode_flag;

    ds->mode = mode;
    mode_flag = m->flag;
    g_gtmain_disp_state.rect[0].x = 0;
    g_gtmain_disp_state.rect[0].y = 0;
    g_gtmain_disp_state.flag = mode_flag;
    g_gtmain_disp_state.rect[0].w = m->w;
    g_gtmain_disp_state.rect[0].h = m->h;
    g_gtmain_disp_state.rect[1].x = m->x2;
    g_gtmain_disp_state.rect[1].y = m->y2;
    g_gtmain_disp_state.rect[1].w = m->w;
    g_gtmain_disp_state.rect[1].h = m->h;
    if (video_flags & 0x20) {
        SetVideoMode(1);
    }
    for (i = 0; i < 2; i++) {
        SetDefDispEnv(&ds->disp[i], ds->rect[i].x, ds->rect[i].y, ds->rect[i].w, ds->rect[i].h);
        SetDefDrawEnv(&ds->draw[i], ds->rect[i].x, ds->rect[i].y, ds->rect[i].w, ds->rect[i].h);
        if (video_flags & 0x10) {
            ds->disp[i].isrgb24 = 1;
        }
        if (video_flags & 8) {
            ds->disp[i].isinter = 1;
        }
        if (video_flags & 0x20) {
#if defined(VERSION_US) || defined(VERSION_EU)
            if (mode == 7 || mode == 37)
#else
            if (mode == 6)
#endif
            {
                ds->disp[i].screen.y = 16;
            } else {
                ds->disp[i].screen.y = 24;
            }
        }
    }
    if ((video_flags & 0x40) == 0) {
        ds->front = 0;
        ds->back = 1;
    }
    ds->vsync = 1;
}
