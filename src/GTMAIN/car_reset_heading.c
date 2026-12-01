#include "car_physics.h"

void car_reset_heading(CarPhys *car)
{
    unsigned short yaw;

    yaw = car->yaw;
    car->f68e = 0;
    car->f28 = 0;
    car->f68c = yaw;
}
