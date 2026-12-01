/* Sets up both display buffers for a video mode: flags & 7 picks the row,
   0x08 interlace, 0x10 24-bit colour, 0x20 PAL, 0x40 keeps front and back. */
#include <sys/types.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>

#include "disp_state.h"

/* Each row: flag, width, height, then the second buffer's x and y;
   only these five columns are read. */
unsigned short k_boot_disp_mode_table[][10] = {
    { 0x0000, 0x0100, 0x00f0, 0x0100, 0x0000, 0x00f0, 0x0200, 0x0010, 0x00ff, 0x0000 },
    { 0x0000, 0x0140, 0x00f0, 0x0000, 0x00f0, 0x01e0, 0x0140, 0x0020, 0x001f, 0x001f },
    { 0x0000, 0x0170, 0x00f0, 0x0180, 0x0000, 0x00f0, 0x0300, 0x0010, 0x0fff, 0x0000 },
    { 0x0000, 0x0200, 0x00f0, 0x0200, 0x0000, 0x00f0, 0x0400, 0x0010, 0xffff, 0x0000 },
    { 0x0000, 0x0280, 0x00f0, 0x0000, 0x00f0, 0x01e0, 0x0280, 0x0020, 0x03ff, 0x03ff },
#if defined(VERSION_US) || defined(VERSION_EU)
    { 0x0000, 0x0280, 0x0100, 0x0000, 0x0100, 0x0000, 0x0000, 0x0000, 0x03ff, 0x03ff },
#endif
    { 0x0001, 0x0280, 0x01e0, 0x0000, 0x0000, 0x01e0, 0x0280, 0x0020, 0x03ff, 0x03ff },
    { 0x0001, 0x0280, 0x0200, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x03ff, 0x03ff },
};
extern DispState g_boot_disp;

void disp_set_mode(int flags)
{
    int mode = flags & 7;
    DispState *v = &g_boot_disp;
    unsigned short *row = k_boot_disp_mode_table[mode];
    int flag;
    int i;

    v->mode = mode;
    flag = row[0];
    g_boot_disp.rect[0].x = 0;
    g_boot_disp.rect[0].y = 0;
    g_boot_disp.flag = flag;
    g_boot_disp.rect[0].w = row[1];
    g_boot_disp.rect[0].h = row[2];
    g_boot_disp.rect[1].x = row[3];
    g_boot_disp.rect[1].y = row[4];
    g_boot_disp.rect[1].w = row[1];
    g_boot_disp.rect[1].h = row[2];
    if (flags & 0x20) {
        SetVideoMode(1);
    }
    for (i = 0; i < 2; i++) {
        SetDefDispEnv(&v->disp[i], v->rect[i].x, v->rect[i].y, v->rect[i].w, v->rect[i].h);
        SetDefDrawEnv(&v->draw[i], v->rect[i].x, v->rect[i].y, v->rect[i].w, v->rect[i].h);
        if (flags & 0x10) {
            v->disp[i].isrgb24 = 1;
        }
        if (flags & 8) {
            v->disp[i].isinter = 1;
        }
        if (flags & 0x20) {
#if defined(VERSION_US) || defined(VERSION_EU)
            if (mode == 7 || mode == 37) {
#else
            if (mode == 6) {
#endif
                v->disp[i].screen.y = 0x10;
            } else {
                v->disp[i].screen.y = 0x18;
            }
        }
    }
    if (!(flags & 0x40)) {
        v->front = 0;
        v->back = 1;
    }
    v->vsync = 1;
}
