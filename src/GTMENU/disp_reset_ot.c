#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "ot_pool.h"

#include "disp_state.h"

extern DispState g_gtmenu_disp_state;

void disp_reset_ot(int target_buf)
{
    DispState *v = &g_gtmenu_disp_state;
    int i;

    switch (target_buf) {
    case 0:
        gtmenu_ot_reset(v->front);
        break;
    case 1:
        gtmenu_ot_reset(v->back);
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            gtmenu_ot_reset(i);
        }
        break;
    }
}
