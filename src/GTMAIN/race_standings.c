/* Race standings: keeps the cars ordered by lap and course distance and
 * gives each car its rank. */
#include "car_physics.h"

extern signed char g_gtmain_cars_by_rank[6];

static int car_compare_standing(CarSlot *cars, int idx1, int idx2)
{
    CarPhys *car1;
    CarPhys *car2;
    int lap1;
    int lap2;

    car1 = &cars[idx1].phys;
    if (car1->finished != 0) {
        return 0;
    }
    car2 = &cars[idx2].phys;
    lap1 = car1->lap;
    if (car1->flags_3a & 2) {
        lap1--;
    }
    lap2 = car2->lap;
    if (car2->flags_3a & 2) {
        lap2--;
    }
    if (lap1 > lap2) {
        return 1;
    }
    if (lap1 < lap2) {
        return -1;
    }
    if (car1->course_dist > car2->course_dist) {
        return 1;
    }
    if (car1->course_dist < car2->course_dist) {
        return -1;
    }
    return 0;
}

void race_standings_init(CarSlot *cars, int count)
{
    int i;
    for (i = 0; i < 6; i++) {
        g_gtmain_cars_by_rank[i] = -1;
    }
    for (i = 0; i < count; i++) {
        cars[i].phys.rank = i + 1;
        g_gtmain_cars_by_rank[i] = i;
    }
}

void race_standings_update(CarSlot *cars, int count)
{
    int i, j;
    for (i = 1; i < count; i++) {
        int cur = g_gtmain_cars_by_rank[i];
        if (cars[cur].phys.finished == 0) {
            for (j = i - 1; j >= 0; j--) {
                if (car_compare_standing(cars, g_gtmain_cars_by_rank[j], cur) >= 0) {
                    break;
                }
                g_gtmain_cars_by_rank[j + 1] = g_gtmain_cars_by_rank[j];
            }
            g_gtmain_cars_by_rank[j + 1] = cur;
        }
    }
    for (i = 0; i < count; i++) {
        cars[g_gtmain_cars_by_rank[i]].phys.rank = i + 1;
    }
}
