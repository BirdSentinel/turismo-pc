/* Race standings: links the cars in finishing order and gives each its place. */
#include "car_physics.h"

extern int g_gtmain_race_order_list_head;
extern int replay_mode;
extern unsigned char g_gtmain_grid_order_map[];
extern short g_gtmain_total_entrant_slots;
extern char g_gtmain_car_slots[];

void sort_race_standings(void)
{
    CarSlot *car;
    CarSlot *p;
    CarSlot *prev;
    unsigned int finish_time;
    int rank;
    int i;

    g_gtmain_race_order_list_head = 0;
    for (i = 0; i < g_gtmain_total_entrant_slots; i++) {
        car = &((CarSlot *)g_gtmain_car_slots)[i];
        finish_time = car->finish_time;
        rank = car->phys.rank;
        prev = 0;
        for (p = (CarSlot *)g_gtmain_race_order_list_head; p != 0; p = p->race_next) {
            if (finish_time < p->finish_time) {
                break;
            }
            if (finish_time == p->finish_time && finish_time == -1 && rank < p->phys.rank) {
                break;
            }
            prev = p;
        }
        car->race_next = p;
        if (prev == 0) {
            g_gtmain_race_order_list_head = (int)car;
        } else {
            prev->race_next = car;
        }
    }
    if (replay_mode == 0) {
        i = 0;
        for (p = (CarSlot *)g_gtmain_race_order_list_head; p != 0; p = p->race_next) {
            g_gtmain_grid_order_map[p->entry] = i;
            p->race_place = i;
            i++;
        }
    }
}
