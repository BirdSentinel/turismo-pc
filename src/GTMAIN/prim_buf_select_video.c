#include "video.h"

int prim_buf_select(int);

void prim_buf_select_video(int use_back_buf)
{
    DispState *v = &g_gtmain_disp_state;

    prim_buf_select(use_back_buf == 0 ? v->front : v->back);
}
