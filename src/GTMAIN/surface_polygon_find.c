#include "gt_render.h"

#define GTE_LDSXYP3(a, b, c) { \
    __asm__ volatile (".set noreorder\n\tmtc2 %0, $15" : : "r"(a)); \
    __asm__ volatile ("mtc2 %0, $15" : : "r"(b)); \
    __asm__ volatile ("mtc2 %0, $15\n\t.set reorder" : : "r"(c)); \
}

typedef struct {
    short x0;
    short z0;
    short shx;
    short shz;
    unsigned short count[16];
    unsigned int **list[16];
} CourseGrid;

typedef struct {
    char lead_padding[0x30];
    int x;
    int y;
    int z;
    char pad3c[0x9c - 0x3c];
    CourseGrid *grid;
    int before_verts_padding;
    int *verts;
} CourseMap;

unsigned int *find_surface_polygon(CourseMap *map, int *pos)
{
    int x, z, cx, cz, n, a, b, c, d, r;
    unsigned int **list;
    unsigned int *poly;
    unsigned int w0, w1;
    int *verts;
    CourseGrid *grid;

    x = (pos[0] - (map->x & ~0xfffff)) >> 8;
    z = (pos[2] - (map->z & ~0xfffff)) >> 8;
    grid = map->grid;
    cx = (x - grid->x0) >> grid->shx;
    cz = (z - grid->z0) >> grid->shz;
    if ((unsigned int)cx < 4 && (unsigned int)cz < 4) {
    x = (x & 0xffff) | (z << 16);
    n = grid->count[cz * 4 + cx];
    list = grid->list[cz * 4 + cx];
    verts = map->verts;
    while (n != 0) {
        n--;
        poly = *list;
        w0 = poly[0];
        w1 = poly[1];
        a = *(int *)((char *)verts + ((w0 & 0x1ff) << 3));
        b = *(int *)((char *)verts + ((w0 >> 6) & 0xff8));
        GTE_LDSXYP3(x, a, b);
        GTE_NCLIP();
        c = *(int *)((char *)verts + ((w0 >> 15) & 0xff8));
        GTE_MFC2(24, r);
        if (r >= 0) {
            GTE_LDSXYP3(x, b, c);
            GTE_NCLIP();
            d = *(int *)((char *)verts + ((w1 & 0x1ff) << 3));
            GTE_MFC2(24, r);
            if (r >= 0) {
                if (!(w0 & 0x40000000)) {
                    GTE_LDSXYP3(x, c, a);
                    GTE_NCLIP();
                    GTE_MFC2(24, r);
                } else {
                    GTE_LDSXYP3(x, c, d);
                    GTE_NCLIP();
                    GTE_MFC2(24, r);
                    if (r < 0)
                        goto next;
                    GTE_LDSXYP3(x, d, a);
                    GTE_NCLIP();
                    GTE_MFC2(24, r);
                }
                if (r >= 0)
                    return poly;
            }
        }
    next:
        list++;
    }
    }
    return 0;
}
