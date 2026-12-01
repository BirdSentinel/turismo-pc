#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "disp_state.h"

extern DispState g_gtmenu_disp_state;

void disp_put_disp_env(int use_back)
{
    DispState *v = &g_gtmenu_disp_state;
    int idx;

    if (use_back == 0) {
        idx = g_gtmenu_disp_state.front;
    } else {
        idx = v->back;
    }
    PutDispEnv(&v->disp[idx]);
}
