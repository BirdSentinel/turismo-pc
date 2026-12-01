/* Chassis height floor and vertical state reset. */
#include "car_physics.h"

int car_apply_body_height_floor(CarPhys *car, int offset)
{
    int floor_height = offset + car->body_pos[2];

    if (floor_height >= car->pos[2]) {
        car->pos[2] = floor_height;
        car->roll_vel = 0;
        car->pitch_vel = 0;
        car->roll = 0;
        car->pitch = 0;
        car->vel[2] = 0;
        return 1;
    }
    return 0;
}
