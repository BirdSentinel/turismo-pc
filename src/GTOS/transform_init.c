/* Resets a transform to no translation, no rotation and an identity matrix. */
#include <sys/types.h>
#include <libgte.h>

struct Transform {
    long t[3];
    SVECTOR rot;
    short m[3][3];              /* 4.12 fixed point */
};

int crt_memset();

void transform_init(struct Transform *xf)
{
    crt_memset(xf, 0, sizeof *xf);
    xf->m[0][0] = 0x1000;
    xf->m[1][1] = 0x1000;
    xf->m[2][2] = 0x1000;
}
