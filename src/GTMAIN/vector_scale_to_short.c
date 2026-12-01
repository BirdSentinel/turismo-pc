#include "vector_math.h"

/* LZCS/LZCR gives the shift for a 13-bit magnitude. */
int vector_scale_to_short(SVECTOR *out, const int *in)
{
    int x, y, z;
    int bits, mag;
    int shift;

    x = in[0];
    y = in[1];
    z = in[2];
    bits = x;
    if (x < 0) bits = -x;
    mag = y;
    if (y < 0) mag = -y;
    bits |= mag;
    mag = z;
    if (z < 0) mag = -z;
    bits |= mag;
    __asm__ volatile (
        "mtc2 %1, $30\n\t"
        "nop\n\t"
        "nop\n\t"
        "mfc2 %0, $31"
        : "=r"(bits) : "r"(bits));
    shift = 19 - bits;
    if (shift < 0) {
        bits = -shift;
        x <<= bits;
        y <<= bits;
        z <<= bits;
    } else {
        x >>= shift;
        y >>= shift;
        z >>= shift;
    }
    out->vx = x;
    out->vy = y;
    out->vz = z;
    return shift;
}
