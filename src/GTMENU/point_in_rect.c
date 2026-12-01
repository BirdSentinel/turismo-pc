/* Whether a point lies inside a rectangle, its right and bottom edges excluded. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

int point_in_rect(RECT *rect, DVECTOR *point)
{
    if ((unsigned int)(point->vx - rect->x) < rect->w) {
        return (unsigned int)(point->vy - rect->y) < rect->h;
    }
    return 0;
}
