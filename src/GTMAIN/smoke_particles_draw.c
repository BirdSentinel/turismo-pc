#include "gt_render.h"

struct Flare {
    unsigned int uv0, uv1, uv2;
    int x, y, z;
    short dqa;
    short pad1a, pad1c;
    unsigned short shade;
};

struct FlarePrim {
    unsigned int tag;
    unsigned char r, g, b, code;
    short x0, y0;
    unsigned int uv0;
    short x1, y1;
    unsigned int uv1;
    short x2, y2;
    unsigned int uv2;
    short x3, y3;
    unsigned int uv3;
};

struct Camera {
    char pad[0x78];
    int x, y, z;
    char before_matrix_padding[0x1c];
    int matrix[8];
};

extern int g_gtmain_flare_alloc_bitmap[4];
extern char g_gtmain_flare_pool[];
extern int g_gtmain_ot_cur_prio5_world;
extern int g_gtmain_active_camera_ptr;
extern unsigned int *g_gtmain_prim_alloc_ptr;
void gtmain_set_rot_matrix_neg_y(int *);

#define ABS(x) ((x) < 0 ? -(x) : (x))

void draw_smoke_particles(void)
{
    struct Flare *f;
    struct FlarePrim *p;
    unsigned int *ot;
    int mask;
    int i, j;
    int dx, dy, dz;
    int a, b, c, t;
    int m, u;
    int lzc, bits, shift, flag, size, sz, sx, sy, z, dqa, shade;
    unsigned int w0, w1, w2;
    unsigned int *slot;

    __asm__ volatile (".set noreorder\n\tctc2 %0, $5" : : "r"(0));
    __asm__ volatile ("ctc2 %0, $6" : : "r"(0));
    __asm__ volatile ("ctc2 %0, $7\n\t.set reorder" : : "r"(0));
    gtmain_set_rot_matrix_neg_y(((struct Camera *)g_gtmain_active_camera_ptr)->matrix);
    __asm__ volatile ("ctc2 %0, $28" : : "r"(0));
    f = (struct Flare *)g_gtmain_flare_pool;
    p = (struct FlarePrim *)g_gtmain_prim_alloc_ptr;
    ot = (unsigned int *)g_gtmain_ot_cur_prio5_world;
    for (i = 0; i < 128; i += 32) {
        mask = g_gtmain_flare_alloc_bitmap[i >> 5];
        for (j = 0; j < 32; j++, f++) {
            if (!((mask >> j) & 1))
                continue;
            dx = f->x;
            dy = f->y;
            dz = f->z;
            dx -= ((struct Camera *)g_gtmain_active_camera_ptr)->x;
            dy -= ((struct Camera *)g_gtmain_active_camera_ptr)->y;
            dz -= ((struct Camera *)g_gtmain_active_camera_ptr)->z;
            a = dx < 0 ? -dx : dx;
            b = dy < 0 ? -dy : dy;
            c = dz < 0 ? -dz : dz;
            if (a < b) { t = a; a = b; b = t; }
            if (a < c) { t = a; a = c; c = t; }
            if (b < c) { t = b; b = c; c = t; }
            t = a + (b >> 1) + (c >> 2);
            if (t > 0x3fffff)
                continue;
            dqa = f->dqa;
            m = dx < 0 ? -dx : dx;
            u = dy < 0 ? -dy : dy;
            m |= u;
            u = dz < 0 ? -dz : dz;
            m |= u;
            __asm__ volatile ("mtc2 %0, $30" : : "r"(m));
            __asm__ volatile ("nop; nop; mfc2 %0, $31" : "=r"(lzc));
            bits = 31 - lzc;
            shift = 0;
            if (bits >= 13) {
                shift = bits - 12;
                dx >>= shift;
                dy >>= shift;
                dz >>= shift;
            }
            __asm__ volatile ("ctc2 %0, $27" : : "r"(dqa));
            __asm__ volatile (".set noreorder\n\tmtc2 %0, $0" : : "r"((dx & 0xffff) | (dy << 16)));
            __asm__ volatile ("mtc2 %0, $1\n\t.set reorder" : : "r"(dz));
            __asm__ volatile ("nop; nop; c2 0x180001");
            w0 = f->uv0;
            w1 = f->uv1;
            w2 = f->uv2;
            __asm__ volatile ("cfc2 %0, $31" : "=r"(flag));
            __asm__ volatile ("mfc2 %0, $14" : "=r"(sx));
            if (flag < 0)
                continue;
            __asm__ volatile ("mfc2 %0, $24" : "=r"(size));
            __asm__ volatile ("mfc2 %0, $19" : "=r"(sz));
            size >>= shift + 8;
            if (size >= 256)
                continue;
            sy = sx >> 16;
            sx = (short)sx;
            z = (sz << shift) >> 13;
            if (z >= 4096)
                z = 4095;
            slot = &ot[z];
            shade = (short)f->shade >> 7;
            p->tag = 0x09000000;
            p->code = 0x2e;
            p->uv0 = w0;
            p->uv1 = w1;
            p->uv2 = w2;
            p->r = shade;
            p->g = shade;
            p->b = shade;
            __asm__ volatile ("swl %0, 37(%1)" : : "r"(w2), "r"(p) : "memory");
            p->x0 = sx - size;
            p->y0 = sy - size;
            p->x1 = sx + size;
            p->y1 = sy - size;
            p->x2 = sx - size;
            p->y2 = sy + size;
            p->x3 = sx + size;
            p->y3 = sy + size;
            {
                unsigned int ot_next;
                unsigned int sh = (unsigned int)p << 8;
                __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(slot));
                __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(slot) : "memory");
                __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(p) : "memory");
            }
            p++;
        }
    }
    g_gtmain_prim_alloc_ptr = (unsigned int *)p;
}
