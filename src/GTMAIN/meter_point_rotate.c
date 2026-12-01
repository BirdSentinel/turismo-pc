extern short gt_sin_tbl[];
extern short gt_cos_tbl[];

int rotate_meter_point(short *point, int angle, int x0, int y0)
{
    int c, s;
    int x, y, xs;
    short v[2];
    int dx;

    angle &= 0xfff;
    c = gt_cos_tbl[angle];
    x = point[0];
    x *= c;
    y = point[1];
    c = y * (short)c;
    s = gt_sin_tbl[angle];
    xs = point[0] * s;
    dx = ((x >> 12) - ((y * s) >> 12) + 576) >> 4;
    point[0] = x0 + dx;
    point[1] = y0 + (((c >> 12) + (xs >> 12) + 576) >> 4);
    return dx;
}
