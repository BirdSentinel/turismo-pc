/* Exchanges the front and back buffers and puts their environments; wait 1 waits for
   the vsync, 2 also for drawing to end first. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "disp_state.h"

extern DispState g_boot_disp;
void disp_apply_envs(void);
void disp_wait_vsync(void);
int disp_set_mask(int);

void disp_swap_buffers(int wait)
{
    DispState *disp = &g_boot_disp;
    int back = disp->back;
    int front = disp->front;

    disp->front = back;
    disp->back = front;
    switch (wait) {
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
