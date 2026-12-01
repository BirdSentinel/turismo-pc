#include <sys/types.h>
#include <libgte.h>

extern short k_gtmain_cos_from_sin_q12_table[4098];
int asin_fixed(short);
int atan2_short(int, int);

void rotation_from_matrix(SVECTOR *rot, MATRIX *mat)
{
    int val;
    short rz;
    short ry_sin;
    short ry_cos;

    rot->vx = asin_fixed(mat->m[1][2]);
    val = mat->m[2][1];
    if (val < 0) {
        val = -val;
    }
    if (val < 0x1000) {
        val = k_gtmain_cos_from_sin_q12_table[val];
    } else {
        val = 0;
    }
    if (val == 0) {
        rz = 0;
        ry_sin = -mat->m[0][1];
        ry_cos = -mat->m[2][1];
    } else {
        rz = atan2_short(mat->m[1][0], mat->m[1][1]);
        ry_sin = mat->m[0][2];
        ry_cos = mat->m[2][2];
    }
    rot->vy = atan2_short(ry_sin, ry_cos);
    rot->vz = rz;
}
