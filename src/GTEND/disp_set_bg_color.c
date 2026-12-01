#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "disp_state.h"
extern DispState g_gtend_disp;

void disp_set_bg_color(unsigned char a0, unsigned char a1, unsigned char a2, unsigned char a3)
{
    DispState *ds = &g_gtend_disp;
    int i;

    for (i = 0; i < 2; i++) {
        ds->draw[i].isbg = a0;
        ds->draw[i].r0 = a1;
        ds->draw[i].g0 = a2;
        ds->draw[i].b0 = a3;
    }
}
