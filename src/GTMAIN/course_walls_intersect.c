typedef struct {
    int x0;
    int z0;
    int after_start_padding;
    int x1;
    int z1;
    int after_end_padding;
    int dist;
    short hit_x;
    short hit_z;
    short lx0;
    short lz0;
    short lz1;
    short lx1;
    short neg_dz;
    short dx;
} WallIntersectProbe;

typedef struct {
    unsigned int verts;
    unsigned int dir;
} CourseWallEdge;

typedef struct {
    int count;
    CourseWallEdge edges[1];
} CourseWallEdgeList;

typedef struct {
    unsigned int xz;
    int pad;
} CourseWallVertex;

typedef struct {
    char lead_padding[0x30];
    int x;
    int y;
    int z;
    char pad3c[0x98 - 0x3c];
    CourseWallEdgeList *walls;
    char pad9c[0xa4 - 0x9c];
    CourseWallVertex *verts;
} WallIntersectCourseMap;

void intersect_course_walls(WallIntersectProbe *quads, WallIntersectCourseMap *map)
{
    CourseWallEdgeList *wl;
    int count;
    CourseWallEdge *edge;
    WallIntersectProbe *p;
    int n;
    int bx, bz;
    int x0, z0, x1, z1;
    int dx, dz;
    int zero;
    WallIntersectProbe *cur, *next;
    CourseWallVertex *verts;
    unsigned int m0, m1;
    int inner;

    wl = map->walls;
    count = wl->count;
    if (count == 0) {
        return;
    }
    edge = wl->edges;
    bx = map->x & ~0xfffff;
    bz = map->z & ~0xfffff;
    p = quads;
    n = 4;
    do {
        x0 = p->x0;
        z0 = p->z0;
        x1 = p->x1;
        z1 = p->z1;
        x0 = (x0 - bx) >> 8;
        z0 = (z0 - bz) >> 8;
        x1 = (x1 - bx) >> 8;
        z1 = (z1 - bz) >> 8;
        dx = x1 - x0;
        dz = z1 - z0;
        p->lx0 = x0;
        p->lz0 = z0;
        p->lz1 = z1;
        p->lx1 = x1;
        if (x0 < -32767 || x0 > 32767 ||
            x1 < -32767 || x1 > 32767 ||
            z0 < -32767 || z0 > 32767 ||
            z1 < -32767 || z1 > 32767) {
            dz = 0;
            dx = 0;
        }
        n--;
        p->neg_dz = -dz;
        p->dx = dx;
        p++;
    } while (n != 0);

    zero = 0;
    __asm__ volatile (
        ".set noreorder\n\t"
        "mtc2 %0, $1\n\t"
        "mtc2 %0, $3\n\t"
        "ctc2 %0, $4\n\t"
        "ctc2 %0, $12\n\t"
        ".set reorder"
        : : "r"(zero)
    );

    cur = quads;
    verts = map->verts;
    m0 = *(unsigned int *)&cur->lx0;
    m1 = *(unsigned int *)&cur->lz1;
    while (count != 0) {
        unsigned int w = edge->verts;
        unsigned int v0, v1;
        count--;
        v0 = verts[w & 0xffff].xz;
        v1 = verts[w >> 16].xz;
        __asm__ volatile ("lwc2 $0, %0" : : "m"(edge->dir));
        __asm__ volatile ("ctc2 %0, $3" : : "r"(v0));
        __asm__ volatile ("ctc2 %0, $8" : : "r"(v0));
        __asm__ volatile ("ctc2 %0, $11" : : "r"(v1));
        inner = 4;
        do {
            int mac1, mac2, mac3;
            __asm__ volatile ("ctc2 %0, $0" : : "r"(m0));
            __asm__ volatile ("ctc2 %0, $1" : : "r"(m1));
            __asm__ volatile ("ctc2 %0, $2" : : "r"(m1));
            __asm__ volatile (
                ".set noreorder\n\t"
                "addi %0, %0, -1\n\t"
                "nop\n\t"
                "nop\n\t"
                "nop\n\t"
                "c2 0x406012\n\t"
                ".set reorder"
                : "=r"(inner)
                : "0"(inner)
            );
            __asm__ volatile ("ctc2 %0, $9" : : "r"(m1));
            __asm__ volatile ("ctc2 %0, $10" : : "r"(m1));
            __asm__ volatile ("lwc2 $2, %0" : : "m"(*(unsigned int *)&cur->neg_dz));
            next = quads;
            if (inner != 0) {
                next = cur + 1;
            }
            m0 = *(unsigned int *)&next->lx0;
            m1 = *(unsigned int *)&next->lz1;
            __asm__ volatile ("mfc2 %0, $27" : "=r"(mac3));
            __asm__ volatile ("mfc2 %0, $25" : "=r"(mac1));
            __asm__ volatile ("mfc2 %0, $26" : "=r"(mac2));
            __asm__ volatile (
                ".set noreorder\n\t"
                "sub %0, %0, %2\n\t"
                "sub %1, %1, %2\n\t"
                "nop\n\t"
                "nop\n\t"
                "c2 0x42e012\n\t"
                ".set reorder"
                : "=r"(mac1), "=r"(mac2) : "r"(mac3), "0"(mac1), "1"(mac2)
            );
            if ((mac1 ^ mac2) < 0) {
                int denom = mac1 - mac2;
                int d3;
                __asm__ volatile ("mfc2 %0, $26" : "=r"(mac2));
                __asm__ volatile ("mfc2 %0, $25" : "=r"(mac3));
                __asm__ volatile ("mfc2 %0, $27" : "=r"(d3));
                mac3 -= mac2;
                d3 -= mac2;
                if ((mac3 ^ d3) < 0) {
                    int best = cur->dist;
                    int t = ((long long)mac1 * 4096) / denom;
                    if (t < best) {
                        int hx, hz;
                        cur->dist = t;
                        __asm__ volatile ("swc2 $0, %0" : "=m"(*(unsigned int *)&cur->hit_x));
                        hx = cur->hit_x;
                        hz = cur->hit_z;
                        cur->hit_x = hz;
                        cur->hit_z = -hx;
                    }
                }
            }
            cur = next;
        } while (inner != 0);
        edge++;
    }
}
