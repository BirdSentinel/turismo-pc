int fixed_sqrt();

#include <sys/types.h>
#include <libgte.h>
int fixed_sqrt(int, int);
int vec2_normalize_q12(DVECTOR *dst, DVECTOR *src)
{
    int x;
    int y;
    int ax;
    int ay;
    int n;
    int len;

    x = src->vx;
    y = src->vy;
    len = 0;
    if (x != 0 || y != 0) {
        ax = x < 0 ? -x : x;
        ay = y < 0 ? -y : y;
        n = ax;
        if (n < ay) {
            n = ay;
        }
        while (n < 4096) {
            n <<= 1;
            x <<= 1;
            y <<= 1;
        }
        n = x * x;
        n += y * y;
        len = fixed_sqrt(n, 0);
        x = (x << 12) / len;
        y = (y << 12) / len;
    }
    dst->vx = x;
    dst->vy = y;
    return len;
}
