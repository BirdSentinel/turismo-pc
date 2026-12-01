/* Course surface queries for the wheel positions in scratchpad RAM. */
#include "wheel_contact.h"

struct SurfaceQuery;
void query_course_surface(struct SurfaceQuery *);

void probe_wheel_surfaces(CarSlot *cars, int count)
{
    int i, j;
    for (i = 0; i < count; i++) {
        for (j = 0; j < 4; j++) {
            query_course_surface((struct SurfaceQuery *)(WHEEL_QUERY_SCRATCHPAD + i * 96 + j * 24));
        }
    }
}
