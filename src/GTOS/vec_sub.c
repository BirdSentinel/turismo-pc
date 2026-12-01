/* Vector subtract for the GTE's 32-bit vectors. */
#include <sys/types.h>
#include <libgte.h>

VECTOR *vec_sub(VECTOR *dst, VECTOR *a, VECTOR *b)
{
    long ax;
    long ay;
    long az;
    long bx;
    long by;
    long bz;

    ax = a->vx;
    ay = a->vy;
    az = a->vz;
    bx = b->vx;
    by = b->vy;
    bz = b->vz;
    dst->vx = ax - bx;
    dst->vy = ay - by;
    dst->vz = az - bz;
    return dst;
}
