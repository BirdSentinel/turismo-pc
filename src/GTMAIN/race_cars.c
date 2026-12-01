#include "car_physics.h"

extern short g_gtmain_active_car_count;
extern char g_gtmain_car_slots[];
extern int g_gtmain_ai_rank_pace_table[];
void race_timing_reset(void);
void car_collision_reset(void);
void race_standings_init(CarSlot *cars, int count);
void race_standings_update(CarSlot *cars, int count);
int course_line_pit_entry(int);

void init_race_cars(void)
{
    int i;
    race_timing_reset();
    car_collision_reset();
    race_standings_init((CarSlot *)g_gtmain_car_slots, g_gtmain_active_car_count);
    race_standings_update((CarSlot *)g_gtmain_car_slots, g_gtmain_active_car_count);
    for (i = 0; i < g_gtmain_active_car_count; i++) {
        CarPhys *p = &((CarSlot *)g_gtmain_car_slots)[i].phys;
        p->idx = i;
        p->f69f = course_line_pit_entry(i);
        if (p->ai_pace_scale == -1) {
            p->ai_pace_scale = g_gtmain_ai_rank_pace_table[p->rank];
        }
    }
}
