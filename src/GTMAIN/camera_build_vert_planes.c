struct Frust {
    short x0, y0, x1, y1;
    short cx, cy, h, pad_x, pad_y;
    char before_normals_padding[78];
    short nx0, ny0, nz0;
    short nx1, ny1, nz1;
    short nx2, ny2, nz2;
};
struct FrustumPlaneVec { short x, y; };
void dvector_normalize(struct FrustumPlaneVec *, struct FrustumPlaneVec *);

void camera_build_vert_planes(struct Frust *a0)
{
    struct FrustumPlaneVec v;
    int pad[6];
    register int a __asm__("$6") = a0->y0;
    register int b __asm__("$18") = a0->y1;
    int cx = a0->cy;
    register int px __asm__("$3") = a0->pad_y;
    register int h __asm__("$17") = a0->h;

    a -= cx;
    a -= px;
    b -= cx;
    b += px;
    {
        register unsigned int hi __asm__("$3") = h << 16;
        register unsigned int lo __asm__("$2") = a & 0xffff;
        *(unsigned int *)&v = lo | hi;
    }
    dvector_normalize(&v, &v);
    {
        register int vx __asm__("$6") = v.x;
        register int vy __asm__("$2") = v.y;
        a0->nx0 = 0;
        a0->ny0 = vy;
        vy = -vx;
        a0->nz0 = vy;
    }
    v.x = b;
    v.y = h;
    dvector_normalize(&v, &v);
    {
        register int vx2 __asm__("$18") = v.x;
        register int vy2 __asm__("$3") = v.y;
        a0->nx1 = 0;
        a0->nx2 = 0;
        a0->ny2 = 0;
        a0->nz2 = -4096;
        a0->ny1 = -vy2;
        a0->nz1 = vx2;
    }
}
