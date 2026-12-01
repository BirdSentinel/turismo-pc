struct Col { unsigned char c[4]; };
extern unsigned int *g_gtmain_prim_alloc_ptr;

static void emit_gouraud_quad(char *ot, unsigned int *xy, struct Col *rgb)
{
    unsigned int **pp = &g_gtmain_prim_alloc_ptr;
    unsigned int *p = *pp;
    register unsigned int prev_link __asm__("$3");
    register unsigned int p8 __asm__("$5");
    p[0] = 0x08000000;
    p[2] = xy[0];
    p[1] = *(unsigned int *)&rgb[0];
    p[4] = xy[1];
    *(struct Col *)&p[3] = rgb[1];
    p[6] = xy[2];
    *(struct Col *)&p[5] = rgb[2];
    p[8] = xy[3];
    *(struct Col *)&p[7] = rgb[3];
    p8 = (unsigned int)p << 8;
    __asm__ volatile (
        "lwl %0, 0(%1)\n\t"
        "swl %2, 2(%3)\n\t"
        "swl %0, 2(%4)"
        : "=r"(prev_link)
        : "r"(ot + 2), "r"(p8), "r"(ot), "r"(p)
        : "memory"
    );
    *pp = p + 9;
}

/* Adds a POLY_G4 rectangle shaded from (r0,g0,b0) along its top edge to
   (r1,g1,b1) along its bottom edge, each channel scaled by bright/256. */

#include <sys/types.h>
#include <libgte.h>

#define POLY_G4_CODE 0x38

static void emit_gouraud_quad();

void draw_vertical_gradient(int ot, int x, int y, int w, int h, int bright, unsigned char r0, unsigned char g0, unsigned char b0, unsigned char r1, unsigned char g1, unsigned char b1)
{
    DVECTOR corners[4];
    short right;
    short bottom;
    union {
        CVECTOR rgb;
        unsigned int word;
    } colors[4];

    corners[0].vy = y;
    corners[1].vy = y;
    bottom = y + h;
    corners[0].vx = x;
    corners[2].vx = x;
    corners[2].vy = bottom;
    corners[3].vy = bottom;
    /* Only the first vertex carries the GPU command byte. */
    colors[0].rgb.cd = POLY_G4_CODE;
    colors[0].rgb.r = r0 * bright >> 8;
    colors[0].rgb.g = g0 * bright >> 8;
    colors[0].rgb.b = b0 * bright >> 8;
    colors[2].rgb.r = r1 * bright >> 8;
    colors[2].rgb.g = g1 * bright >> 8;
    colors[2].rgb.b = b1 * bright >> 8;
    right = x + w;
    corners[1].vx = right;
    corners[3].vx = right;
    colors[1] = colors[0];
    colors[3] = colors[2];
    emit_gouraud_quad(ot, corners, colors);
}
asm("\t.globl\tdraw_gradient_rect\ndraw_gradient_rect = draw_vertical_gradient\n");
