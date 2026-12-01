/* The line to rejoin from another: line 6's pick, or -1 when already on line 6. */
#include "course_line.h"

int course_line_rejoin(int line)
{
    int next;

    if (line != 6) {
        next = course_line_pick(6);
    } else {
        next = -1;
    }
    return next;
}
