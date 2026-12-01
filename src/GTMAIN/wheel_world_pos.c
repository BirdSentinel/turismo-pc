#include "vector_math.h"

struct Vec { int x, y, z; };
struct Ctx {
    char lead_padding[864];
    struct Vec b;
    char before_matrix_padding[8];
    char m[56];
    struct Vec v;
};

void wheel_world_pos(struct Ctx *a0, int a1, int a2, int a3)
{
    register int rx __asm__("$5") = a1 << 4;
    register int ry __asm__("$6") = a2 << 4;
    register int rz __asm__("$7") = a3 << 4;
    a0->v.y = ry;
    __asm__("" : : : "memory");
    {
        register struct Vec *vp __asm__("$6") = &a0->v;
        register struct Vec *vp0 __asm__("$4");
        __asm__("" : "=r"(vp) : "0"(vp));
        vp0 = vp;
        __asm__("" : "=r"(vp0) : "0"(vp0) : "memory");
        a0->v.x = rx;
        a0->v.z = rz;
        rotate_vector_long(&vp0->x, (short *)a0->m, &vp->x);
    }
    {
        register int x __asm__("$5") = a0->v.x;
        register int y __asm__("$6") = a0->v.y;
        register int bx __asm__("$2") = a0->b.x;
        register int z __asm__("$7") = a0->v.z;
        register int bz __asm__("$3") = a0->b.z;
        bx += x;
        a0->v.x = bx;
        {
            register int by __asm__("$2") = a0->b.y;
            bz += z;
            a0->v.z = bz;
            by += y;
            a0->v.y = by;
        }
    }
}
asm("\t.globl\twheel_set_world_pos\nwheel_set_world_pos = wheel_world_pos\n");
