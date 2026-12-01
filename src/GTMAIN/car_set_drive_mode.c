/* A car's drive mode: entering one moves the car to the line that mode drives. */
#include "car_physics.h"
#include "course_line.h"

extern short g_gtmain_active_car_count;
void course_line_sync_waypoint(int car_addr);
void car_collision_clear_car(int idx, int count);

int car_set_drive_mode(CarPhys *car, int mode)
{
    int line;

    switch (mode) {
    case DRIVE_PIT_IN:
        car->flags_3a |= 8;
    case DRIVE_PIT_OUT:
        if (car->line == 3)
            break;
        line = course_line_pit_in(car->line);
        if (line == -1)
            return 0;
        car_set_line((int)car, line);
        break;
    case DRIVE_PIT_STOP:
        line = course_line_pit_stop(car->line);
        if (line == -1)
            return 0;
        car_set_line((int)car, line);
        car_collision_clear_car(car->idx, g_gtmain_active_car_count);
        break;
    case DRIVE_RACE:
        car->ai_recovery_state = 0;
    case DRIVE_FINISHED:
    default:
        if (car->drive_mode == DRIVE_PIT_IN)
            goto rejoin;
        if (car->drive_mode == DRIVE_PIT_STOP || car->drive_mode == DRIVE_PIT_OUT) {
    case DRIVE_MODE_5:
        rejoin:
            line = course_line_pick(6);
            car_set_line((int)car, line);
        } else if (car->state == 0 &&
                   car->drive_mode == DRIVE_RACE) {
            course_line_sync_waypoint((int)car);
        }
        break;
    case DRIVE_MODE_6:
    case DRIVE_STOPPED:
        break;
    }
    car->drive_mode = mode;
    return 1;
}
