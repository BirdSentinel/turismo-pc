struct Frust {
    short x0, y0, x1, y1;
    short cx, cy, h;
    char before_slopes_padding[22];
    short r0, r1, r2, r3;
    short p[16];
};

void camera_calc_edges(struct Frust *a0)
{
    a0->r0 = ((a0->x0 - a0->cx) << 12) / a0->h;
    a0->r2 = ((a0->x1 - a0->cx) << 12) / a0->h;
    a0->r1 = ((a0->cy - a0->y0) << 12) / a0->h;
    a0->r3 = ((a0->cy - a0->y1) << 12) / a0->h;
    a0->p[0] = a0->x0;
    a0->p[1] = a0->y0;
    a0->p[2] = a0->x1;
    a0->p[3] = a0->y0;
    a0->p[4] = a0->x0;
    a0->p[5] = a0->y1;
    a0->p[6] = a0->x1;
    a0->p[7] = a0->y1;
    a0->p[8] = a0->x0;
    a0->p[11] = a0->y0;
    a0->p[12] = a0->x1;
    a0->p[15] = a0->y1;
}
