/* Frame flip: exchange the front and back buffers, wait as WAIT asks, show the new front. */
#include "video.h"

int video_set_disp_mask();
void video_apply_envs();
void video_wait_vsync();

extern int g_gtmain_back_buffer_idx, g_gtmain_front_buffer_idx;

void video_flip_alias(int wait)
{
    int front;
    int back;
    DispState *v;

    front = g_gtmain_front_buffer_idx;
    back = g_gtmain_back_buffer_idx;
    v = &g_gtmain_disp_state;
    g_gtmain_back_buffer_idx = front;
    g_gtmain_front_buffer_idx = back;
    if (wait != 1) {
        if (wait == 2) {
            DrawSync(0);
            video_wait_vsync();
        }
    } else {
        video_wait_vsync();
    }
    video_apply_envs();
    if (v->disp_mask == 0) {
        video_set_disp_mask(1);
    }
}
