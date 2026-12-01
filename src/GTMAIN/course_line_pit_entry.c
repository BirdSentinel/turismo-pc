/* The pit-lane entry a car stops at: none (0) when the course has no pit lane. */
#include "course_line.h"

int course_line_pit_entry(int idx)
{
    int entry;

    if (g_gtmain_course_line_tbl_ptr->lines[4] == 0) {
        entry = 0;
    } else {
        entry = idx + 3;
    }
    return entry;
}
