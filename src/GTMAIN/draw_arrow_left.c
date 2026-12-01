/* Draws a 12-high arrow pointing left, its tip at (x, y). */
int draw_flat_triangle();

void draw_arrow_left_gtmain(int ot, int x, int y, int color)
{
    short xy[8];
    int right;

    xy[0] = x;
    right = x + 6;
    xy[1] = y;
    xy[2] = right;
    xy[3] = y - 6;
    xy[4] = right;
    xy[5] = y + 6;
    draw_flat_triangle(ot, xy, color);
}
asm("\t.globl\tdraw_arrow_left\ndraw_arrow_left = draw_arrow_left_gtmain\n");
