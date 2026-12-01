#include "garage_car.h"
#include "menu_event.h"

extern volatile short carwash_spin;
extern volatile short carwash_frames;
short g_gtmenu_carwash_dirt_level = 0;
short g_gtmenu_carwash_dirt_step = 0;
int g_gtmenu_carwash_active_flag = 0;
#ifdef VERSION_US
asm("\t.globl\tg_gtmenu_us_carwash_active_flag\ng_gtmenu_us_carwash_active_flag = g_gtmenu_carwash_active_flag\n");
#elif defined(VERSION_EU)
asm("\t.globl\tg_gtmenu_eu_carwash_active_flag\ng_gtmenu_eu_carwash_active_flag = g_gtmenu_carwash_active_flag\n");
#endif
extern int g_gtmenu_carwash_prev_handler;
extern int g_gtmenu_active_event_handler;
int garage_get_car(int);
int garage_get_current_car(void);
void car_preview_set_dirt(int);
void carwash_event(MenuEvent *);

void carwash_open(void)
{
    GarageCar *car;
    volatile int *slot;
    int previousCallback;

    if (garage_get_current_car() < 0) {
        *(char *)&g_gtmenu_carwash_active_flag = 0;
    } else {
        *(char *)&g_gtmenu_carwash_active_flag = 1;
    }
    slot = &g_gtmenu_active_event_handler;
    previousCallback = *slot;
    carwash_spin = 5;
    carwash_frames = 0;
    *slot = (int)carwash_event;
    g_gtmenu_carwash_prev_handler = previousCallback;

    car = (GarageCar *)garage_get_car(garage_get_current_car());
    g_gtmenu_carwash_dirt_level = car->dirt;
    g_gtmenu_carwash_dirt_step = g_gtmenu_carwash_dirt_level / 225;
    car_preview_set_dirt(car->dirt);
}
