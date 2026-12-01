#include "video.h"

void video_apply_draw_env(int buffer_select)
{
    DispState *v = &g_gtmain_disp_state;
    int idx;

    if (buffer_select == 0) {
        idx = g_gtmain_disp_state.front;
    } else {
        idx = v->back;
    }
    PutDrawEnv(&v->draw[idx]);
}
