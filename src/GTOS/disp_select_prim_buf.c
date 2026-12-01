/* Display: points primitive allocation at the front or back buffer's area. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "display.h"

void prim_buf_select();

void disp_select_prim_buf(int which)
{
    DispState *ds = &g_gtos_disp_state;
    int index;

    if (which == DISP_FRONT)
        index = ds->front;
    else
        index = ds->back;
    prim_buf_select(index);
}
