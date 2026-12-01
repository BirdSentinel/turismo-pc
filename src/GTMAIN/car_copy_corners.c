/* Copies the car's current set of body corner points into the other set. */
#include "car_physics.h"

void car_copy_corners(CarPhys *car)
{
    int cur = car->edge_side;
    int dst = 1 - cur;
    int i;
    for (i = 0; i < 4; i++) {
        car->edge[dst][i].x = car->edge[cur][i].x;
        car->edge[dst][i].z = car->edge[cur][i].z;
    }
}
