/* The starting grid's slot positions in the course data. */
#include "course_data.h"

int *course_grid_pos(int slot)
{
    return g_gtmain_course_data_ptr->grid_pos[slot];
}
