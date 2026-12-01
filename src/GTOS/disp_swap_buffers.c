/* Display: swaps the front and back buffers, optionally waiting first, and
   shows the display if it is still masked. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "display.h"

/* What a flip waits for before putting the new environments. */
#define FLIP_WAIT_VSYNC 1
#define FLIP_WAIT_DRAW 2

void disp_set_mask(int);
void disp_apply_envs();
void disp_wait_vsync();

void disp_swap_buffers(int wait)
{
    DispState *ds = &g_gtos_disp_state;
    int back = ds->back;
    int front = ds->front;

    ds->front = back;
    ds->back = front;
    switch (wait) {
    case FLIP_WAIT_DRAW:
        DrawSync(0);
        /* fall through */
    case FLIP_WAIT_VSYNC:
        disp_wait_vsync();
        break;
    }
    disp_apply_envs();
    if (ds->disp_mask == 0) {
        disp_set_mask(1);
    }
}
