/* Measures how far along the course a car's four corners reach: the least and
 * greatest course distance, each taken within half a lap of the car's sector. */
#include "car_physics.h"

extern int *g_gtmain_track_nodes_ptr;
int course_distance();

void car_corner_course_span(CarPhys *car, int *out_min, int *out_max)
{
    int min = 0x7fffffff;
    int max = (int)0x80000001;
    int lap = *g_gtmain_track_nodes_ptr;
    int half = lap / 2;
    int i;
    int point[3];

    for (i = 0; i < 4; i++) {
        /* kept: the plain form compiles differently; cause not established */
        CarPhys *row = (CarPhys *)((char *)car + ((i << 3) + (car->edge_side << 5)));
        int dist;
        point[0] = row->edge[0][0].x << 4;
        point[1] = car->pos[2] << 4;
        point[2] = row->edge[0][0].z << 4;
        dist = course_distance(car->course_sector, point);
        if (dist > half)
            dist -= lap;
        if (dist < min)
            min = dist;
        if (dist > max)
            max = dist;
    }
    *out_min = min;
    *out_max = max;
}
