/* Select the primitive buffer belonging to the front (0) or back display buffer. */

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "disp_state.h"

extern DispState g_gtend_disp;
void prim_buf_select(int);

void disp_reset_prim_buf(int which)
{
    DispState *ds = &g_gtend_disp;
    int value;

    if (which == 0)
        value = ds->front;
    else
        value = ds->back;
    prim_buf_select(value);
}
