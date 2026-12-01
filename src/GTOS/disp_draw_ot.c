/* Display: draws the front or back buffer's ordering table. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "display.h"

void ot_pool_draw_buf(int);

void disp_draw_ot(int which)
{
    DispState *ds = &g_gtos_disp_state;
    int index;

    if (which == DISP_FRONT)
        index = ds->front;
    else
        index = ds->back;
    ot_pool_draw_buf(index);
}
