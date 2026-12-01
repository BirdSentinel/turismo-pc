/* A rightward arrowhead, 12 pixels high, with its tip at (x, y). */
int add_poly_f3();

int draw_arrow_right(int ot, int x, int y, int color)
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
    return add_poly_f3(ot, xy, color);
}
