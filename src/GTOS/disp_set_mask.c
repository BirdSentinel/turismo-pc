/* Display: shows or masks the display and records which. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "display.h"

void disp_set_mask(int on)
{
    g_gtos_disp_state.disp_mask = on;
    SetDispMask(on != 0);
}
