typedef struct {
    short x0;
    short y0;
    short x1;
    short y1;
    short cx;
    short cy;
    short dist;
    unsigned char pad0E[22];
    short s24;
    short s26;
    short s28;
    short s2A;
    short v[8];
    short p3C;
    short pad3E[2];
    short p42;
    short p44;
    short before_bottom_edge_padding[2];
    short p4A;
} ViewportFrustum;

void camera_update_viewport_bounds(ViewportFrustum *a0)
{
    register int d0 __asm__("$7");
    register int d1 __asm__("$6");
    register int d2 __asm__("$5");
    register int d3 __asm__("$3");

    d0 = ((a0->x0 - a0->cx) << 12) / a0->dist;
    __asm__("" : : : "memory");
    d1 = ((a0->x1 - a0->cx) << 12) / a0->dist;
    __asm__("" : : : "memory");
    d2 = ((a0->cy - a0->y0) << 12) / a0->dist;
    __asm__("" : : : "memory");
    d3 = ((a0->cy - a0->y1) << 12) / a0->dist;
    __asm__("" : : : "memory");
    {
        unsigned short p3c;
        a0->v[0] = a0->x0;
        a0->v[1] = a0->y0;
        a0->v[2] = a0->x1;
        a0->v[3] = a0->y0;
        a0->v[4] = a0->x0;
        a0->v[5] = a0->y1;
        a0->v[6] = a0->x1;
        a0->v[7] = a0->y1;
        p3c = a0->x0;
        a0->s24 = d0;
        a0->s28 = d1;
        a0->s26 = d2;
        a0->s2A = d3;
        __asm__("" : : : "memory");
        a0->p3C = p3c;
        __asm__("" : : : "memory");
    }
    a0->p42 = a0->y0;
    a0->p44 = a0->x1;
    a0->p4A = a0->y1;
}
