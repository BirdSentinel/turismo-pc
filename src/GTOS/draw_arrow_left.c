/* A leftward arrowhead, 12 pixels high, with its tip at (x, y). */
int add_poly_f3();

void draw_arrow_left(int ot, int x, int y, int color)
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
    add_poly_f3(ot, xy, color);
}
