/* Length of a vector in units of 1024 coordinate steps. */

#include <sys/types.h>
#include <libgte.h>

int fixed_sqrt();

int camera_distance(VECTOR *dir)
{
    int x;
    int y;
    int z;

    x = dir->vx >> 10;
    y = dir->vy >> 10;
    z = dir->vz >> 10;
    return fixed_sqrt(x * x + y * y + z * z, 0);
}
