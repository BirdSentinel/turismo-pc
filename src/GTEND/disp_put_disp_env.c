/* Puts the front (back 0) or back buffer's display environment. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "disp_state.h"
extern DispState g_gtend_disp;

void disp_put_disp_env(int back)
{
    DispState *ds = &g_gtend_disp;
    int idx = (back == 0) ? g_gtend_disp.front : ds->back;

    PutDispEnv(&ds->disp[idx]);
}
