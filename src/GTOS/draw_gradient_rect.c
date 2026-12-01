struct Col { unsigned char c[4]; };
extern unsigned int *g_gtos_gpu_pkt_ptr;

static void add_poly_g4(char *a0, unsigned int *a1, struct Col *a2)
{
    unsigned int **pp = &g_gtos_gpu_pkt_ptr;
    unsigned int *p = *pp;
    register unsigned int ot_next __asm__("$3");
    register unsigned int p8 __asm__("$5");
    p[0] = 0x08000000;
    p[2] = a1[0];
    p[1] = *(unsigned int *)&a2[0];
    p[4] = a1[1];
    *(struct Col *)&p[3] = a2[1];
    p[6] = a1[2];
    *(struct Col *)&p[5] = a2[2];
    p[8] = a1[3];
    *(struct Col *)&p[7] = a2[3];
    p8 = (unsigned int)p << 8;
    __asm__ volatile (
        "lwl %0, 0(%1)\n\t"
        "swl %2, 2(%3)\n\t"
        "swl %0, 2(%4)"
        : "=r"(ot_next)
        : "r"(a0 + 2), "r"(p8), "r"(a0), "r"(p)
        : "memory"
    );
    *pp = p + 9;
}

static void add_poly_g4();

/* Adds a POLY_G4 (code 0x38) rectangle shaded from (r0,g0,b0) along its top edge
   to (r1,g1,b1) along its bottom edge, each channel scaled by bright/256. */
void draw_gradient_rect(int ot, int x, int y, int w, int h, int bright, unsigned char r0, unsigned char g0, unsigned char b0, unsigned char r1, unsigned char g1, unsigned char b1)
{
    short xy[8];
    int rgb[4];

    ((unsigned char *)rgb)[3] = 0x38;
    ((unsigned char *)rgb)[0] = (r0 * bright) >> 8;
    ((unsigned char *)rgb)[1] = (g0 * bright) >> 8;
    ((unsigned char *)rgb)[2] = (b0 * bright) >> 8;
    ((unsigned char *)rgb)[8] = (r1 * bright) >> 8;
    ((unsigned char *)rgb)[9] = (g1 * bright) >> 8;
    ((unsigned char *)rgb)[10] = (b1 * bright) >> 8;
    rgb[1] = rgb[0];
    rgb[3] = rgb[2];
    xy[0] = x;
    xy[1] = y;
    xy[2] = x + w;
    xy[3] = y;
    xy[4] = x;
    xy[5] = y + h;
    xy[6] = x + w;
    xy[7] = y + h;
    add_poly_g4(ot, xy, rgb);
}
