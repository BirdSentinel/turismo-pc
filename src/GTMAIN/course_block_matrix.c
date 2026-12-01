#include <sys/types.h>
#include <libgte.h>

typedef struct {
    char lead_padding[0x28];
    short scale;
    short shift;
    int x, y, z;
    SVECTOR org;
    MATRIX m;
    MATRIX sm;
    char before_light_matrix_padding[0x360 - 0x80];
    MATRIX lm;
    long lv[3];
} Camera;

typedef struct {
    char lead_padding[0x2c];
    int w;
    int x, y, z;
} Target;

void setup_course_block_matrix(Camera *c, Target *t)
{
    int tx, ty, tz;
    int cx, cy, cz;
    int dx, dy, dz;
    unsigned long long d;
    long long sx, sy, sz, sw;
    unsigned long long lim;
    int n, s;
    int fz, fy, fx;
    MATRIX *lm;
    volatile long *lt;
    volatile long *lv;
    long *tr;
    SVECTOR *org;
    MATRIX *m;
    MATRIX *sm;
    volatile int *p;
    int rot_mat_odd, rot_mat_even;
    int light_mat_even, light_mat_odd;
    int view_mat_even, view_mat_odd;
    int b0, b1, b2;
    int e0, e1, e2;
    int l0, l1, l2;
    int q0, q1, q2;
    int k2, k3, k4, k5, k7, k8;
    int ox, oy, oz;
    int u0, u1, u2;


    tx = t->x;
    n = 0;
    cx = c->x;
    lm = &c->lm;
    lt = c->lm.t;
    sx = (long long)(tx - cx) * (tx - cx);
    ty = t->y;
    cy = c->y;
    sy = (long long)(ty - cy) * (ty - cy);
    tz = t->z;
    cz = c->z;
    sz = (long long)(tz - cz) * (tz - cz);
    sw = (long long)t->w * t->w;
    d = sx + sy + sz + sw;
    lv = c->lv;
    tr = c->m.t;
    org = &c->org;
    m = &c->m;
    sm = &c->sm;
    lim = 0x400000000000ULL;
    while (d > lim) {
        d >>= 2;
        n++;
    }
    c->scale = 5 - n;
    s = n + 8;
    c->shift = n;
    /* kept: anchor s = n + 8 ahead of row 0 in gcc-2.7.2 backward sched2 */
    __asm__ ("" : "=r"(lm) : "0"(lm), "r"(s));
    q0 = lm->m[0][0] >> n;
    q1 = lm->m[0][1] >> n;
    sm->m[0][0] = q0;
    k2 = lm->m[0][2] >> n;
    /* kept: gcc-2.7.2 backward sched2 prioritizes aliasing sh->lh->srav (3) over sh (2) */
    __asm__ ("" : "=r"(q1) : "0"(q1), "r"(k2));
    sm->m[0][1] = q1;
    sm->m[0][2] = k2;
    k4 = lm->m[1][1] >> n;
    k3 = lm->m[1][0] >> n;
    sm->m[1][0] = k3;
    p = (volatile int *)sm;
    k5 = lm->m[1][2] >> n;
    /* kept: same backward sched2 priority inversion on row 1 */
    __asm__ ("" : "=r"(k4) : "0"(k4), "r"(k5));
    sm->m[1][1] = k4;
    sm->m[1][2] = k5;
    q2 = lm->m[2][0] >> n;
    /* kept: origin mask has priority 1 vs q2 shift priority 6 in backward sched2 */
    __asm__ volatile ("");
    ox = (cx - (tx & ~0xfffff)) >> s;
    oy = (cz - (tz & ~0xfffff)) >> s;
    oz = ty & ~0xfffff;
    fx = (tx & 0xfffff) >> 8;
    fy = (ty & 0xfffff) >> 8;
    fz = (tz & 0xfffff) >> 8;
    oz = (cy - oz) >> s;
    k7 = lm->m[2][1] >> n;
    sm->m[2][0] = q2;
    k8 = lm->m[2][2] >> n;
    sm->m[2][1] = k7;
    sm->m[2][2] = k8;
    org->vx = ox;
    org->vy = oy;
    org->vz = oz;
    __asm__ volatile (
        "lw %1, 0(%2)\n\t"
        "lw %0, 4(%2)\n\t"
        "ctc2 %1, $0\n\t"
        "lw %1, 8(%2)\n\t"
        "ctc2 %0, $1\n\t"
        "lw %0, 12(%2)\n\t"
        "ctc2 %1, $2\n\t"
        "lw %1, 16(%2)\n\t"
        "ctc2 %0, $3\n\t"
        ".set noreorder\n\t"
        "ctc2 %1, $4\n\t"
        ".set reorder"
        : "=&r"(rot_mat_odd), "=&r"(rot_mat_even) : "r"(p)
    );
    __asm__ volatile ("mtc2 %0, $0" : : "r"((fx & 0xffff) | (fz << 16)));
    __asm__ volatile (".set noreorder\n\tmtc2 %0, $1\n\t.set reorder" : : "r"(fy));
    u0 = lt[0];
    u1 = lt[1];
    p = (volatile int *)lm;
    __asm__ volatile ("nop; nop; c2 0x486012");
    dx = (tx - u0) >> 20;
    dy = (ty - u1) >> 20;
    u2 = lt[2];
    light_mat_even = p[0];
    dz = (tz - u2) >> 20;
    light_mat_odd = p[1];
    __asm__ volatile ("ctc2 %0, $8" : : "r"(light_mat_even));
    light_mat_even = p[2];
    __asm__ volatile ("ctc2 %0, $9" : : "r"(light_mat_odd));
    light_mat_odd = p[3];
    __asm__ volatile ("ctc2 %0, $10" : : "r"(light_mat_even));
    light_mat_even = p[4];
    __asm__ volatile ("ctc2 %0, $11" : : "r"(light_mat_odd));
    __asm__ volatile (".set noreorder\n\tctc2 %0, $12\n\t.set reorder" : : "r"(light_mat_even));
    __asm__ volatile (".set noreorder\n\tmfc2 %0, $25\n\t.set reorder" : "=r"(e0));
    __asm__ volatile ("mfc2 %0, $26" : "=r"(e1));
    __asm__ volatile ("mfc2 %0, $27" : "=r"(e2));
    p = (volatile int *)m;
    l0 = lv[0];
    l1 = lv[1];
    __asm__ volatile ("nop; nop; c2 0x4a6012");
    view_mat_even = p[0];
    l2 = lv[2];
    view_mat_odd = p[1];
    __asm__ volatile ("ctc2 %0, $16" : : "r"(view_mat_even));
    view_mat_even = p[2];
    __asm__ volatile ("ctc2 %0, $17" : : "r"(view_mat_odd));
    view_mat_odd = p[3];
    __asm__ volatile ("ctc2 %0, $18" : : "r"(view_mat_even));
    view_mat_even = p[4];
    __asm__ volatile ("ctc2 %0, $19" : : "r"(view_mat_odd));
    __asm__ volatile (".set noreorder\n\tctc2 %0, $20\n\t.set reorder" : : "r"(view_mat_even));
    __asm__ volatile (".set noreorder\n\tmfc2 %0, $25\n\t.set reorder" : "=r"(b0));
    __asm__ volatile ("mfc2 %0, $26" : "=r"(b1));
    __asm__ volatile ("mfc2 %0, $27" : "=r"(b2));
    __asm__ volatile ("mtc2 %0, $0" : : "r"((dx & 0xffff) | (dy << 16)));
    __asm__ volatile (".set noreorder\n\tmtc2 %0, $1\n\t.set reorder" : : "r"(dz));
    /* kept: balance local-alloc qty_compare_1 weights for b0/b1/l0/l1/l2/b2 */
    __asm__ ("" : : "r"(b0), "r"(b1));
    b0 >>= n;
    b1 >>= n;
    __asm__ volatile ("nop; nop; c2 0x446012");
    b2 >>= n;
    fx = b0 - e0;
    fy = b1 - e1;
    fz = b2 - e2;
    __asm__ volatile ("mfc2 %0, $25\n\tmfc2 %1, $26\n\tmfc2 %2, $27" : "=r"(dx), "=r"(dy), "=r"(dz));
    l0 = (dx - l0) >> n;
    l1 = (dy - l1) >> n;
    l0 += fx;
    l1 = fy - l1;
    l2 = ((dz - l2) >> n) + fz;
    __asm__ volatile ("ctc2 %0, $5" : : "r"(l0));
    __asm__ volatile (".set noreorder\n\tctc2 %0, $6\n\t.set reorder" : : "r"(l1));
    __asm__ volatile (".set noreorder\n\tctc2 %0, $7\n\t.set reorder" : : "r"(l2));
    /* kept: balance local-alloc qty_compare_1 weights for l0/l1 vs l2/b2 */
    __asm__ ("" : : "r"(l0), "r"(l1), "r"(l1), "r"(l1));
    tr[0] = l0;
    tr[1] = l1;
    tr[2] = l2;

}

