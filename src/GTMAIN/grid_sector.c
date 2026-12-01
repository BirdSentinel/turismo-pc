/* The course sector that holds the starting grid's origin. */
int *course_grid_origin(void);
int find_course_sector(int *pos);

int grid_course_sector(void)
{
    return find_course_sector(course_grid_origin());
}
