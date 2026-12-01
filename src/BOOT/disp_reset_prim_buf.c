/* Restarts the primitive buffer of the display state's front or back buffer. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "disp_state.h"

extern DispState g_boot_disp;
void prim_buf_reset();

void disp_reset_prim_buf(int back)
{
    DispState *disp = &g_boot_disp;
    int idx;

    if (back == 0) {
        idx = disp->front;
    } else {
        idx = disp->back;
    }
    prim_buf_reset(idx);
}
