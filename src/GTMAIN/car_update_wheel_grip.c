/* Looks up each axle's w32 from its first wheel's slip through the car's
 * front and rear curves, and sets it on both wheels of the axle. */
#include "car_physics.h"

int curve_table_lookup();

void car_update_wheel_grip(CarPhys *car)
{
    int front_slip;
    int front;
    int rear_slip;
    int rear;

    front_slip = car->w[0].slip;
    front = curve_table_lookup((char *)car + 0x42c, front_slip);
    rear_slip = car->w[2].slip;
    car->w[1].w32 = front;
    car->w[0].w32 = front;
    rear = curve_table_lookup((char *)car + 0x450, rear_slip);
    car->w[3].w32 = rear;
    car->w[2].w32 = rear;
}
