/* Sets both draw environments' background clear flag and colour. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "disp_state.h"

extern DispState g_boot_disp;

void disp_set_bg_color(unsigned char isbg, unsigned char r, unsigned char g, unsigned char b)
{
    DispState *disp = &g_boot_disp;
    int i;

    for (i = 0; i < 2; i++) {
        disp->draw[i].isbg = isbg;
        disp->draw[i].r0 = r;
        disp->draw[i].g0 = g;
        disp->draw[i].b0 = b;
    }
}
