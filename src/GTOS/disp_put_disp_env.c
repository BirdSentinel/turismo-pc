#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "display.h"

void disp_put_disp_env(int use_back)
{
    DispState *ds = &g_gtos_disp_state;
    int idx = (use_back == 0) ? g_gtos_disp_state.front : ds->back;

    PutDispEnv(&ds->disp[idx]);
}
