/* License test control: the test's mode, target and limit, and its result time. */
#include "race_ctrl.h"

int oval_track_distance(int *pos);

int race_ctrl_init(int mode, CarPhys *car, int target, int limit)
{
    g_gtmain_race_ctrl_state.state = RACE_CTRL_RESET;
    g_gtmain_race_ctrl_state.mode = mode;
    g_gtmain_race_ctrl_state.target = target;
    g_gtmain_race_ctrl_state.limit = limit;
    g_gtmain_race_ctrl_state.time = 0x157529ff;
    if (mode == 4) {
        int dist = oval_track_distance(car->pos);
        car->course_dist = dist;
        if (dist <= 0x3dffff) {
            car->lap = 1;
        }
    }
    return 0;
}

void race_ctrl_record_split_time(unsigned int time)
{
    switch (g_gtmain_race_ctrl_state.mode) {
    case 1:
        break;
    case 2:
        if (time < g_gtmain_race_ctrl_state.time) {
            g_gtmain_race_ctrl_state.time = time;
        }
        break;
    case 3:
        break;
    case 4:
        break;
    }
}

void race_ctrl_record_lap_time(unsigned int time)
{
    switch (g_gtmain_race_ctrl_state.mode) {
    case 1:
        break;
    case 2:
        break;
    case 3:
        if (time < g_gtmain_race_ctrl_state.time) {
            g_gtmain_race_ctrl_state.time = time;
        }
        break;
    case 4:
        break;
    }
}

void race_ctrl_record_target_time(int lap, int time)
{
    switch (g_gtmain_race_ctrl_state.mode) {
    case 1:
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        if (g_gtmain_race_ctrl_state.target == lap) {
            g_gtmain_race_ctrl_state.time = time;
        }
        break;
    }
}
