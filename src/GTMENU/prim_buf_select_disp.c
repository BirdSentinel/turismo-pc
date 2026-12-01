/* Points primitive allocation at the packet buffer of the front (0) or back display buffer. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "disp_state.h"

extern DispState g_gtmenu_disp_state;
void prim_buf_switch();

void prim_buf_select_disp(int which)
{
    DispState *disp = &g_gtmenu_disp_state;
    int buf;

    if (which == 0) {
        buf = disp->front;
    } else {
        buf = disp->back;
    }
    prim_buf_switch(buf);
}
