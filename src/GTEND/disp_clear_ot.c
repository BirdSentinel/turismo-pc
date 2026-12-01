/* Clears the ordering tables of the front (0) or back (1) display buffer, or both (2). */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "disp_state.h"
extern DispState g_gtend_disp;
void ot_pool_clear(int);

void disp_clear_ot(int which)
{
    DispState *ds = &g_gtend_disp;
    int i;

    switch (which) {
    case 0:
        ot_pool_clear(ds->front);
        break;
    case 1:
        ot_pool_clear(ds->back);
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            ot_pool_clear(i);
        }
        break;
    }
}
