/* Display: clears the front, back or both ordering tables. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "display.h"

void ot_pool_clear_buf(int);

void disp_clear_ot(int which)
{
    DispState *ds = &g_gtos_disp_state;
    int i;

    switch (which) {
    case DISP_FRONT:
        ot_pool_clear_buf(ds->front);
        break;
    case DISP_BACK:
        ot_pool_clear_buf(ds->back);
        break;
    case DISP_BOTH:
        for (i = 0; i < 2; i++) {
            ot_pool_clear_buf(i);
        }
        break;
    }
}
