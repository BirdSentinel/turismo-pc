/* The next line over toward line 1 (2 to 0, 0 or 6 to 1), or -1 when there is none. */
#include "course_line.h"

int course_line_toward_1(int line)
{
    switch (line) {
    case 2:
        if (g_gtmain_course_line_tbl_ptr->lines[0] != 0) {
            return 0;
        }
    case 0:
    case 6:
        if (g_gtmain_course_line_tbl_ptr->lines[1] != 0) {
            return 1;
        }
    case 1:
    case 3:
    case 4:
    case 5:
    default:
        return -1;
    }
}
