/* Clears a car's packed pedal levels (drive mode 4 in update_car_physics). */
#include "car_physics.h"

void car_clear_pedal_flags(CarPhys *car)
{
    car->f7ae = 0;
}
