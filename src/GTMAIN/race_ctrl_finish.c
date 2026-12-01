#include "race_ctrl.h"

int car_set_drive_mode();

void race_ctrl_finish(int car)
{
    int mode;
    g_gtmain_race_ctrl_state.state = RACE_CTRL_FINISHED;
    switch (g_gtmain_race_ctrl_state.mode) {
    case 3:
        mode = 1;
        break;
    case 4:
        mode = 6;
        break;
    default:
        mode = 5;
        break;
    }
    car_set_drive_mode(car, mode);
}
