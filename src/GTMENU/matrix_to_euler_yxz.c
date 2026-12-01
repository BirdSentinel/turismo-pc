/* A rotation matrix's angles (4096 to a turn): X from its arcsine, Y and Z by arctangent. */
#include <sys/types.h>
#include <libgte.h>

extern short k_gtmenu_cos_from_sin_table[];
int fixed_asin();
int fixed_atan2();

void matrix_to_euler_yxz(SVECTOR *ang, MATRIX *m)
{
    int c;
    int vz;
    short y_num;
    short y_den;

    ang->vx = fixed_asin(m->m[1][2]);
    c = m->m[2][1];
    if (c < 0) {
        c = -c;
    }
    if (c < 4096) {
        c = k_gtmenu_cos_from_sin_table[c];
    } else {
        c = 0;
    }
    if (c == 0) {
        y_num = -m->m[0][1];
        y_den = -m->m[2][1];
        vz = 0;
    } else {
        vz = fixed_atan2(m->m[1][0], m->m[1][1]);
        y_num = m->m[0][2];
        y_den = m->m[2][2];
    }
    ang->vy = fixed_atan2(y_num, y_den);
    ang->vz = vz;
}
