/* The pit lane (line 4) when the course has it and the car is not already on it, else -1. */
#include "course_line.h"

int course_line_pit_stop(int line)
{
    if (g_gtmain_course_line_tbl_ptr->lines[4] == 0) {
        return -1;
    }
    if (line == 4) {
        return -1;
    }
    return 4;
}
