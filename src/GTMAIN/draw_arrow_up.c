/* Draws a 12-wide arrow pointing up, its tip at (x, y). */
int draw_flat_triangle();

void draw_arrow_up_gtmain(int ot, int x, int y, int color)
{
    short xy[8];
    int bottom;

    xy[1] = y;
    bottom = y + 6;
    xy[0] = x;
    xy[2] = x + 6;
    xy[3] = bottom;
    xy[4] = x - 6;
    xy[5] = bottom;
    draw_flat_triangle(ot, xy, color);
}
asm("\t.globl\tdraw_arrow_up\ndraw_arrow_up = draw_arrow_up_gtmain\n");
