/* Matrix library: rotation angles (4096 = one turn) recovered from a rotation matrix. */
#include <sys/types.h>
#include <libgte.h>

extern short k_gtos_sqrt_one_minus_sq_tbl[];
int fixed_asin(short);
int fixed_atan2(int, int);

void matrix_to_rot(SVECTOR *rot, MATRIX *mat)
{
    int cos_x;
    short rz;
    short ry_sin;
    short ry_cos;

    rot->vx = fixed_asin(mat->m[1][2]);
    cos_x = mat->m[2][1];
    if (cos_x < 0) {
        cos_x = -cos_x;
    }
    if (cos_x < 0x1000) {
        cos_x = k_gtos_sqrt_one_minus_sq_tbl[cos_x];
    } else {
        cos_x = 0;
    }
    if (cos_x == 0) {
        rz = 0;
        ry_sin = -mat->m[0][1];
        ry_cos = -mat->m[2][1];
    } else {
        rz = fixed_atan2(mat->m[1][0], mat->m[1][1]);
        ry_sin = mat->m[0][2];
        ry_cos = mat->m[2][2];
    }
    rot->vy = fixed_atan2(ry_sin, ry_cos);
    rot->vz = rz;
}
