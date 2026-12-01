/* Championship qualifying: computer cars' times spread in random pairs behind a base time. */
#include "car_physics.h"

extern int g_gtmain_race_rng_seed;
extern short g_gtmain_total_entrant_slots;
extern char g_gtmain_car_slots[];
int random_next(int *);

void generate_qualifying_times(int base_time)
{
    int seed;
    int *state = &seed;
    unsigned int interval;
    int count;
    int i;
    CarSlot *car;

    *state = g_gtmain_race_rng_seed;
    interval = (unsigned int)random_next(state) % 500;
    count = 0;
    for (i = 0; i < g_gtmain_total_entrant_slots; i++) {
        car = &((CarSlot *)g_gtmain_car_slots)[i];
        if (!(car->flags & 1)) {
            car->finish_time = base_time + (unsigned int)random_next(state) % interval;
            if (!(count++ & 1)) {
                base_time += interval;
                interval = (unsigned int)random_next(state) % 1000 + 250;
            }
        }
    }
}
