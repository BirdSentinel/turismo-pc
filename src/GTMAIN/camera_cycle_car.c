/* Race camera: triangle and cross step the followed car one place up or down the order. */

#include "race_camera.h"

#if defined(VERSION_US)
#define g_gtmain_active_event_kind g_gtmain_us_active_event_kind
#elif defined(VERSION_EU)
#define g_gtmain_active_event_kind g_gtmain_eu_active_event_kind
#endif

extern unsigned char g_gtmain_active_event_kind;
CarSlot *find_car_by_rank(int);

void camera_cycle_car(RaceCamera *cam, int buttons)
{
    int pad = buttons;
    int step;
    CarSlot *car;

    if (g_gtmain_active_event_kind != 2) {
        step = 0;
        if (pad & 0x10)
            step = pad | ~pad;
        if (pad & 0x40)
            ++step;
        if (step) {
            car = find_car_by_rank(cam->car->phys.rank + step);
            if (car)
                cam->car = car;
        }
    }
}
