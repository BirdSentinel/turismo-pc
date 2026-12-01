/* Puts a car on a racing line. */
#include "car_physics.h"
#include "course_line.h"

void course_line_sync_waypoint(int car_addr);

void car_set_line(int car_addr, int line)
{
    ((CarPhys *)car_addr)->line = line;
    course_line_sync_waypoint(car_addr);
}
