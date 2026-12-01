/* Sets up both display buffers for a video mode: flags & 7 picks the row,
   0x08 interlace, 0x10 24-bit colour, 0x20 PAL, 0x40 keeps front and back. */
#include <sys/types.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>

/* A row of the mode table: only its first five columns are read. */
typedef struct {
    unsigned short flag, w, h, x2, y2, unused_columns[5];
} ModeInfo;
#include "disp_state.h"
extern ModeInfo k_gtend_display_mode_table[];
extern DispState g_gtend_disp;

void disp_set_mode(int flags)
{
    int mode = flags & 7;
    DispState *ds = &g_gtend_disp;
    ModeInfo *m = &k_gtend_display_mode_table[mode];
    int i;
    int mode_flag;

    ds->mode = mode;
    mode_flag = m->flag;
    g_gtend_disp.rect[0].x = 0;
    g_gtend_disp.rect[0].y = 0;
    g_gtend_disp.flag = mode_flag;
    g_gtend_disp.rect[0].w = m->w;
    g_gtend_disp.rect[0].h = m->h;
    g_gtend_disp.rect[1].x = m->x2;
    g_gtend_disp.rect[1].y = m->y2;
    g_gtend_disp.rect[1].w = m->w;
    g_gtend_disp.rect[1].h = m->h;
    if (flags & 0x20) {
        SetVideoMode(1);
    }
    for (i = 0; i < 2; i++) {
        SetDefDispEnv(&ds->disp[i], ds->rect[i].x, ds->rect[i].y, ds->rect[i].w, ds->rect[i].h);
        SetDefDrawEnv(&ds->draw[i], ds->rect[i].x, ds->rect[i].y, ds->rect[i].w, ds->rect[i].h);
        if (flags & 0x10) {
            ds->disp[i].isrgb24 = 1;
        }
        if (flags & 8) {
            ds->disp[i].isinter = 1;
        }
        if (flags & 0x20) {
#if defined(VERSION_US) || defined(VERSION_EU)
            if (mode == 7 || mode == 37) {
#else
            if (mode == 6) {
#endif
                ds->disp[i].screen.y = 16;
            } else {
                ds->disp[i].screen.y = 24;
            }
        }
    }
    if ((flags & 0x40) == 0) {
        ds->front = 0;
        ds->back = 1;
    }
    ds->vsync = 1;
}
