/* The starting grid's origin in the course data. */
#include "course_data.h"

int *course_grid_origin(void)
{
    return g_gtmain_course_data_ptr->grid_origin;
}
