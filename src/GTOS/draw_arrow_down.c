/* A downward arrowhead, 12 pixels wide, with its tip at (x, y). */
int add_poly_f3();

void draw_arrow_down(int ot, int x, int y, int color)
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
    add_poly_f3(ot, xy, color);
}
