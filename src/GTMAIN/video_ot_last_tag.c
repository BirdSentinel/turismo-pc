#include "video.h"

u_long *gtmain_ot_last_tag(int);

u_long *video_ot_last_tag(int buffer_select)
{
    DispState *v = &g_gtmain_disp_state;

    return gtmain_ot_last_tag(buffer_select == 0 ? v->front : v->back);
}
