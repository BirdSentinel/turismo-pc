#include <sys/types.h>
#include <libetc.h>
#include "video.h"

void video_wait_vsync(void)
{
    DispState *v = &g_gtmain_disp_state;
    int wait = g_gtmain_disp_state.vsync;

    if (wait == 0) {
        return;
    }
    if (wait == 1) {
        VSync(0);
    } else {
        VSync(v->vsync);
    }
}
