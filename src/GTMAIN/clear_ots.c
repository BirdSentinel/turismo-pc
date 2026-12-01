#include "video.h"

void ot_clear_pool();

void clear_ots(int target)
{
    DispState *v = &g_gtmain_disp_state;
    int i;

    switch (target) {
    case 0:
        ot_clear_pool(v->front);
        break;
    case 1:
        ot_clear_pool(v->back);
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            ot_clear_pool(i);
        }
        break;
    }
}
