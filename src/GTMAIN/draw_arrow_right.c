/* Draws a 12-high arrow pointing right, its tip at (x, y). */
int draw_flat_triangle();

int draw_arrow_right_gtmain(int ot, int x, int y, int color)
{
    int left;
    short xy[8];

    left = x - 6;
    xy[0] = left;
    xy[1] = y - 6;
    xy[2] = x;
    xy[3] = y;
    xy[4] = left;
    xy[5] = y + 6;
    return draw_flat_triangle(ot, xy, color);
}
asm("\t.globl\tdraw_arrow_right\ndraw_arrow_right = draw_arrow_right_gtmain\n");
