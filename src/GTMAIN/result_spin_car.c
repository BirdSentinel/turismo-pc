#include "result_menu.h"

/* Results screens: turns the previewed car a step each frame. */
void result_spin_car(void)
{
    short yaw = RESULT_MENU.car_yaw + 10;
    RESULT_MENU.car_yaw = yaw;
    if (yaw >= 4096) {
        RESULT_MENU.car_yaw = yaw - 4096;
    }
}
