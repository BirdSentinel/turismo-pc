#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "disp_state.h"

extern DispState g_boot_disp;
void ot_pool_clear();

void ot_clear_disp(int buffer_select)
{
    DispState *v = &g_boot_disp;
    int i;

    switch (buffer_select) {
    case 0:
        ot_pool_clear(v->front);
        break;
    case 1:
        ot_pool_clear(v->back);
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            ot_pool_clear(i);
        }
        break;
    }
}
