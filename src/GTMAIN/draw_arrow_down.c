/* Draws a 12-wide arrow pointing down, its tip at (x, y). */
int draw_flat_triangle();

void draw_arrow_down_gtmain(int ot, int x, int y, int color)
{
    int top;
    short xy[8];

    top = y - 6;
    xy[0] = x - 6;
    xy[1] = top;
    xy[2] = x + 6;
    xy[3] = top;
    xy[4] = x;
    xy[5] = y;
    draw_flat_triangle(ot, xy, color);
}
asm("\t.globl\tdraw_arrow_down\ndraw_arrow_down = draw_arrow_down_gtmain\n");
