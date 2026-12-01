/* Battle races: each frame, the catch-up between the two cars, applied to
   both from their lap and position difference. */
#ifndef VERSION_US
#include "car_physics.h"

extern int g_gtmain_catchup_boost_max_q12;
void battle_apply_catchup();
void car_progress_diff();

void battle_update_catchup(CarPhys *car0, CarPhys *car1)
{
    int lap_diff;
    int pos_diff;

    if (g_gtmain_catchup_boost_max_q12 != 0) {
        car_progress_diff(car0, car1, &lap_diff, &pos_diff);
        battle_apply_catchup(car0, car1, lap_diff, pos_diff);
        battle_apply_catchup(car1, car0, -lap_diff, -pos_diff);
    }
}
#endif
