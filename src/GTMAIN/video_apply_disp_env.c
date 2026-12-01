#include "video.h"

void video_apply_disp_env(int use_back)
{
    DispState *v = &g_gtmain_disp_state;
    int idx;

    if (use_back == 0) {
        idx = v->front;
    } else {
        idx = v->back;
    }
    PutDispEnv(&v->disp[idx]);
}
