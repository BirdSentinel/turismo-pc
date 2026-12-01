/* Display: waits the vertical blanks a flip asks for. */
#include <sys/types.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>
#include "display.h"

void disp_wait_vsync(void)
{
    DispState *ds = &g_gtos_disp_state;
    int n = ds->vsync;

    if (n != 0) {
        if (n == 1) {
            VSync(0);
        } else {
            VSync(ds->vsync);
        }
    }
}
