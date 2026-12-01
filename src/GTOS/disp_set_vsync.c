/* Display: sets the vertical blanks a flip waits. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "display.h"

void disp_set_vsync(int vsync)
{
    g_gtos_disp_state.vsync = vsync;
}
