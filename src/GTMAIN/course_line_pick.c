/* Picks the first line the course has from a preferred line's fallback order. */
#include "course_line.h"

static int k_gtmain_course_line_fallback_order[7][6] = {
    { 0, 6, 1, 2, 3, 5 },
    { 1, 6, 0, 2, 3, 5 },
    { 2, 6, 0, 1, 3, 5 },
    { 3, 6, 0, 1, 2, 5 },
    { 4, -1, -1, -1, -1, -1 },
    { 5, 3, 6, 0, 1, 2 },
    { 6, 0, 1, 2, 3, 5 },
};

int course_line_pick(unsigned int pref)
{
    int i;
    if (pref >= 7) {
        pref = 0;
    }
    for (i = 0; i < 6; i++) {
        int id = k_gtmain_course_line_fallback_order[pref][i];
        if (g_gtmain_course_line_tbl_ptr->lines[id] != 0) {
            return id;
        }
    }
    return -1;
}
