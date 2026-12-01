/* Line 3 when the course has it and the car is not already on it, else -1. */
#include "course_line.h"

int course_line_pit_in(int line)
{
    if (g_gtmain_course_line_tbl_ptr->lines[3] == 0) {
        return -1;
    }
    if (line == 3) {
        return -1;
    }
    return 3;
}
