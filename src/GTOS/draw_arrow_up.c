/* An upward arrowhead, 12 pixels wide, with its tip at (x, y). */
int add_poly_f3();

void draw_arrow_up(int ot, int x, int y, int color)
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
    add_poly_f3(ot, xy, color);
}
