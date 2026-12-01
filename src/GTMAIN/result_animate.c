#include "result_menu.h"

void result_animate(void)
{
    if (RESULT_MENU.lap_slide > 0) {
        RESULT_MENU.lap_slide--;
    }
    if (RESULT_MENU.total_slide > 0) {
        RESULT_MENU.total_slide--;
    }
    RESULT_MENU.color_cycle = (RESULT_MENU.color_cycle + 1) & 3;
}
