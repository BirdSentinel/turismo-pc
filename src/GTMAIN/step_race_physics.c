#include "wheel_contact.h"

#ifdef VERSION_EU
#define race_clock_tick race_clock_tick_eu
#endif

extern short start_countdown_seconds;
extern char g_gtmain_car_slots[];
extern short g_gtmain_active_car_count;
extern signed char g_gtmain_cars_by_rank[];
extern unsigned char g_gtmain_active_event_kind;

void update_car_render_pose();
void update_car_body_poses();
void update_race_progress();
void race_clock_tick(void);
void build_wheel_surface_queries();
#ifdef VERSION_US
int battle_update_catchup();
#else
void battle_update_catchup();
#endif
void ai_update_catchup();
void race_standings_update();

static __inline__ void step_collision(CarSlot *cars, int count)
{
    int i;
    for (i = 0; i < count; i++) {
        CarSlot *c = &cars[i];
        c->phys.collision_flags = 0;
    }
    if (start_countdown_seconds == 0) {
        update_car_collisions(cars, count);
    }
}

void step_race_physics(void)
{
    int i;

    update_car_physics((CarSlot *)g_gtmain_car_slots, g_gtmain_active_car_count);
    step_collision((CarSlot *)g_gtmain_car_slots, g_gtmain_active_car_count);
    build_wheel_surface_queries(g_gtmain_car_slots, g_gtmain_active_car_count);
    probe_wheel_surfaces((CarSlot *)g_gtmain_car_slots, g_gtmain_active_car_count);
    update_wheel_contacts((CarSlot *)g_gtmain_car_slots, g_gtmain_active_car_count);
    update_car_body_poses(g_gtmain_car_slots, g_gtmain_active_car_count);
    race_standings_update(g_gtmain_car_slots, g_gtmain_active_car_count);
    update_race_progress(g_gtmain_car_slots, g_gtmain_active_car_count);
    race_clock_tick();
    for (i = 0; i < g_gtmain_active_car_count; i++) {
        update_car_render_pose(&((CarSlot *)g_gtmain_car_slots)[i]);
    }
    switch (g_gtmain_active_event_kind) {
    case 0:
    case 3:
    case 5:
        for (i = 0; i < ((CarSlot *)g_gtmain_car_slots)[0].phys.rank - 1; i++) {
            ai_update_catchup(&((CarSlot *)g_gtmain_car_slots)[g_gtmain_cars_by_rank[i + 1]].phys, &((CarSlot *)g_gtmain_car_slots)[g_gtmain_cars_by_rank[i]].phys);
        }
        for (i = ((CarSlot *)g_gtmain_car_slots)[0].phys.rank; i < g_gtmain_active_car_count; i++) {
            ai_update_catchup(&((CarSlot *)g_gtmain_car_slots)[g_gtmain_cars_by_rank[i - 1]].phys, &((CarSlot *)g_gtmain_car_slots)[g_gtmain_cars_by_rank[i]].phys);
        }
        break;
    case 2:
        battle_update_catchup(&((CarSlot *)g_gtmain_car_slots)[0].phys, &((CarSlot *)g_gtmain_car_slots)[1].phys);
        break;
    case 1:
    case 4:
        break;
    }
}
