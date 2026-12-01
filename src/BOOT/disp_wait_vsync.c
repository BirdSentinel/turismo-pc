/* Waits for the vertical blank a flip asks for: none, the next one, or the count in vsync. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>

#include "disp_state.h"

extern DispState g_boot_disp;

void disp_wait_vsync(void)
{
    DispState *disp = &g_boot_disp;
    int mode = disp->vsync;

    if (mode == 0) {
        return;
    }
    if (mode == 1) {
        VSync(0);
    } else {
        VSync(disp->vsync);
    }
}
