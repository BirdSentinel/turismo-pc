/* Shows a notice for a car: a timed notice always replaces the current one, an untimed one
 * only once the current one's timer has run out. */
#include "car_physics.h"

void car_set_notice(int car_addr, int notice, int timer)
{
    CarPhys *car = (CarPhys *)car_addr;

    if (timer != 0 || car->timer_7ad == 0) {
        car->f7ac = notice;
        car->timer_7ad = timer;
    }
}
