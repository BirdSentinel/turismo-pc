/* Frame drawing: draw the ordering table of the front (0) or back (nonzero) buffer. */
#include "video.h"

void ot_draw();

void video_draw_ot_alias(int buf)
{
    DispState *v = &g_gtmain_disp_state;
    int idx;

    if (buf == 0) {
        idx = v->front;
    } else {
        idx = v->back;
    }
    ot_draw(idx);
}
