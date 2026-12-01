/* Sets both draw environments' background clear flag and colour. */
#include "video.h"

void video_set_bg_color(unsigned char isbg, unsigned char r, unsigned char g, unsigned char b)
{
    DispState *disp = &g_gtmain_disp_state;
    int i;

    for (i = 0; i < 2; i++) {
        disp->draw[i].isbg = isbg;
        disp->draw[i].r0 = r;
        disp->draw[i].g0 = g;
        disp->draw[i].b0 = b;
    }
}
