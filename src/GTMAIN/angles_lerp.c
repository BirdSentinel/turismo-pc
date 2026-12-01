#include "vector_math.h"

void angles_lerp(SVECTOR *out, const SVECTOR *from, const SVECTOR *to, int frac)
{
    int y0;
    int y1;
    int x0;
    int x1;
    int z0;
    int z1;

    y0 = from->vy;
    y1 = to->vy;
    x0 = from->vx;
    x1 = to->vx;
    z0 = from->vz;
    z1 = to->vz;
    out->vy = (((y1 - y0) << 20 >> 20) * frac >> 12) + y0;
    out->vx = (((x1 - x0) << 20 >> 20) * frac >> 12) + x0;
    out->vz = (((z1 - z0) << 20 >> 20) * frac >> 12) + z0;
}
