/* The next line over toward line 2 (1 to 0, 0 or 6 to 2), or -1 when there is none. */
#include "course_line.h"

int course_line_toward_2(unsigned int line)
{
    int next;

    switch (line) {
    case 1:
        if (g_gtmain_course_line_tbl_ptr->lines[0] != 0) {
            next = 0;
            break;
        }
    case 0: case 6:
        if (g_gtmain_course_line_tbl_ptr->lines[2] != 0) {
            next = 2;
            break;
        }
    case 2:
    case 3:
    case 4:
    case 5:
    default:
        next = -1;
        break;
    }
    return next;
}
