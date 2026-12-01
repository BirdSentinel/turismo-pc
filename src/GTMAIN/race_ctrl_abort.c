#include "race_ctrl.h"

int car_set_drive_mode();

void race_ctrl_abort(int car)
{
    g_gtmain_race_ctrl_state.state = RACE_CTRL_ABORTED;
    car_set_drive_mode(car, 5);
}
