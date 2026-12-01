/* Sets a car's control mode and the drive mode it starts in. */
#include "car_physics.h"

void car_set_control_mode(CarPhys *car, int mode)
{
    car->state = mode;
    switch ((signed char)mode) {
    case 0: case 2:
        car->drive_mode = DRIVE_RACE;
        break;
    case 4:
        car->drive_mode = DRIVE_STOPPED;
        break;
    }
}
