/* Whether a car driving its line (state 2) is at that line's first or last segment. */
#include "car_physics.h"
#include "course_line.h"

int car_at_line_endpoint(CarPhys *car)
{
    int count;
    if (car->state != 2) return 0;
    if (car->line == 3) return 0;
    if (car->line == 4) return 0;
    if (car->ai_recovery_state != 0) return 0;
    count = g_gtmain_course_line_tbl_ptr->lines[car->line]->count;
    if (car->line_seg == 0) return 1;
    if (car->line_seg == count - 1) return 1;
    return 0;
}
