#include "gt_render.h"

typedef struct {
    char lead_padding[0x30];
    int x;
    int y;
    int z;
    char pad3c[0xa4 - 0x3c];
    int *verts;
} CourseMap;


int interpolate_surface_height(CourseMap *map, int *poly, int *pos)
{
    int x, z, ybase, w0, w1, cx, cz, w, r, flags, y0;
    int dx, dz;
    int wx, wz;
    int dxA, dzA, dxB, dzB, den;
    char *verts;
    short *a, *b, *c, *v0, *v1, *v2, *v3;
    short ctr[3];
    long long num;

    wx = pos[0] - (map->x & ~0xfffff);
    x = wx >> 8;
    wz = pos[2] - (map->z & ~0xfffff);
    z = wz >> 8;
    ybase = map->y & ~0xfffff;
    w0 = poly[0];
    verts = (char *)map->verts;
    w1 = poly[1];
    if (!(w0 & 0x40000000)) {
        a = (short *)(verts + ((w0 & 0x1ff) << 3));
        b = (short *)(verts + ((w0 >> 6) & 0xff8));
        c = (short *)(verts + ((w0 >> 15) & 0xff8));
    } else {
        v0 = (short *)(verts + ((w0 & 0x1ff) << 3));
        v1 = (short *)(verts + ((w0 >> 6) & 0xff8));
        v2 = (short *)(verts + ((w0 >> 15) & 0xff8));
        v3 = (short *)(verts + ((w1 & 0x1ff) << 3));
        flags = 0;
        ctr[0] = cx = (v0[0] + v1[0] + v2[0] + v3[0]) / 4;
        ctr[1] = cz = (v0[1] + v1[1] + v2[1] + v3[1]) / 4;
        ctr[2] = (v0[2] + v1[2] + v2[2] + v3[2]) / 4;
        __asm__ volatile ("ctc2 %0, $0" : : "r"(x - cx));
        __asm__ volatile ("ctc2 %0, $2" : : "r"(z - cz));
        w = *(int *)v0;
        dz = w >> 16;
        w <<= 16;
        dx = w >> 16;
        w = dx - cx;
        __asm__ volatile ("mtc2 %0, $9" : : "r"(w));
        w = dz - cz;
        __asm__ volatile ("mtc2 %0, $10" : : "r"(w));
        __asm__ volatile ("nop; nop; c2 0x170000c");
        w = *(int *)v1;
        dz = w >> 16;
        w <<= 16;
        dx = (w >> 16) - cx;
        dz -= cz;
        GTE_MFC2(27, w);
        if (w > 0)
            flags |= 1;
        __asm__ volatile (".set noreorder; mtc2 %0, $9; mtc2 %1, $10; .set reorder" : : "r"(dx), "r"(dz));
        __asm__ volatile ("nop; nop; c2 0x170000c");
        w = *(int *)v2;
        dz = w >> 16;
        w <<= 16;
        dx = (w >> 16) - cx;
        dz -= cz;
        GTE_MFC2(27, w);
        if (w > 0)
            flags |= 2;
        __asm__ volatile (".set noreorder; mtc2 %0, $9; mtc2 %1, $10; .set reorder" : : "r"(dx), "r"(dz));
        __asm__ volatile ("nop; nop; c2 0x170000c");
        w = *(int *)v3;
        dz = w >> 16;
        w <<= 16;
        dx = (w >> 16) - cx;
        dz -= cz;
        GTE_MFC2(27, w);
        if (w > 0)
            flags |= 4;
        __asm__ volatile (".set noreorder; mtc2 %0, $9; mtc2 %1, $10; .set reorder" : : "r"(dx), "r"(dz));
        __asm__ volatile ("nop; nop; c2 0x170000c");
        GTE_MFC2(27, w);
        if (w > 0)
            flags |= 8;

        c = ctr;
        switch (flags) {
        case 1: case 3: case 7:
            a = v3; b = v0;
            break;
        case 4: case 12: case 13:
            a = v1; b = v2;
            break;
        case 8: case 9: case 11:
            a = v2; b = v3;
            break;
        case 2: case 5: case 6: case 10: case 14:
            a = v0; b = v1;
            break;
        default:
            a = v0; b = v1;
            break;
        }
    }
    dzB = b[1] - c[1];
    x -= c[0];
    dxB = b[0] - c[0];
    z -= c[1];
    dxA = a[0] - c[0];
    y0 = c[2];
    dzA = a[1] - c[1];
    den = dxA * dzB - dzA * dxB;
    num = (long long)(a[2] - y0) * (dzB * x - dxB * z);
    num += (long long)(b[2] - y0) * (dxA * z - dzA * x);
    if (den == 0)
        r = 0;
    else
        r = (num << 8) / den;
    r += y0 << 8;
    return r + ybase;
}
