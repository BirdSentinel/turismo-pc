#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include "disp_state.h"

extern DispState g_gtmenu_disp_state;

/* Wait out a flip as the display state asks: not at all, one VSync(0), or VSync(vsync). */
void disp_wait_vsync(void)
{
    DispState *disp = &g_gtmenu_disp_state;
    int mode = g_gtmenu_disp_state.vsync;

    if (mode == 0) {
        return;
    }
    if (mode == 1) {
        VSync(0);
    } else {
        VSync(disp->vsync);
    }
}
