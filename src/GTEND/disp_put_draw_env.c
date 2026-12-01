/* Puts the front (back 0) or back buffer's drawing environment. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "disp_state.h"
extern DispState g_gtend_disp;

void disp_put_draw_env(int back)
{
    DispState *ds = &g_gtend_disp;
    int idx = (back == 0) ? g_gtend_disp.front : ds->back;

    PutDrawEnv(&ds->draw[idx]);
}
