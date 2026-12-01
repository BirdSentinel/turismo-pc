/* The frame loop's VSync hook: counts vblanks and calls the running loop's vblank callback. */
#include "frame_loop.h"

void frame_loop_vsync_cb(void)
{
    g_boot_frame_vsync_wait++;
    g_boot_frame_vblank_count++;
    g_boot_frame_vblank_cb();
}
