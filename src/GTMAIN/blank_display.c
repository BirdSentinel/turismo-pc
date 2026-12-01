#include <sys/types.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>

static RECT upper_buffer_rect = { 0, 0, 320, 240 };
static RECT lower_buffer_rect = { 0, 240, 320, 240 };
char g_gtmain_mirror_outer_frame_rect[8] = { 0, 0, 0, 0, 109, 0, 31, 0 };
char g_gtmain_mirror_inner_frame_rect[8] = { 1, 0, 1, 0, 108, 0, 30, 0 };
int video_set_disp_mask();
void video_apply_draw_env();

void blank_display(void)
{
    VSync(0);
    video_set_disp_mask(0);
    video_apply_draw_env(0);
    ClearImage(&upper_buffer_rect, 0, 0, 0);
    DrawSync(0);
    ClearImage(&lower_buffer_rect, 0, 0, 0);
    DrawSync(0);
}
