/* Flips the display buffers. mode 1 waits for vertical blank first, mode 2
   for drawing to finish and then vertical blank. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "disp_state.h"

extern DispState g_gtmenu_disp_state;
void disp_apply_envs(void);
void disp_wait_vsync(void);
int disp_set_mask(int);

void disp_swap_buffers(int mode)
{
    DispState *disp = &g_gtmenu_disp_state;
    int back = disp->back;
    int front = disp->front;

    disp->front = back;
    disp->back = front;
    switch (mode) {
    case 2:
        DrawSync(0);
        /* fall through */
    case 1:
        disp_wait_vsync();
    }
    disp_apply_envs();
    if (disp->disp_mask == 0) {
        disp_set_mask(1);
    }
}
