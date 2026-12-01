/* Draws the ordering tables of the display state's front or back buffer. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "disp_state.h"

extern DispState g_boot_disp;
void ot_pool_draw();

void disp_draw_ot(int back)
{
    DispState *disp = &g_boot_disp;
    int idx;

    if (back == 0) {
        idx = disp->front;
    } else {
        idx = disp->back;
    }
    ot_pool_draw(idx);
}
