/* Finds the car holding a race position, wrapping past either end of the field. */
#include "car_physics.h"

extern char g_gtmain_car_slots[];
extern short g_gtmain_active_car_count;

CarSlot *find_car_by_rank(int rank)
{
    int count = g_gtmain_active_car_count;
    int i;
    CarSlot *car;

    if (rank <= 0) {
        rank = count;
    } else if (rank > count) {
        rank = 1;
    }
    for (i = 0; i < count; i++) {
        car = &((CarSlot *)g_gtmain_car_slots)[i];
        if (car->driver != 3 && rank == car->phys.rank) {
            return car;
        }
    }
    return 0;
}
