#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "disp_state.h"

extern DispState g_boot_disp;

void disp_put_draw_env(int use_back)
{
    DispState *v = &g_boot_disp;
    int idx;

    if (use_back == 0) {
        idx = g_boot_disp.front;
    } else {
        idx = v->back;
    }
    PutDrawEnv(&v->draw[idx]);
}
