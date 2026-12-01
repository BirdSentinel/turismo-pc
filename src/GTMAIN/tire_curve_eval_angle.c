int wrap_angle(int);
int curve_table_lookup(int, int);

int tire_curve_eval_angle(int a0, int a1)
{
    int ang = wrap_angle(a1);
    short sign;
    int a;
    if (ang < -1024) {
        a = ang + 2048;
        sign = -1;
    } else if (ang < 0) {
        a = -ang;
        sign = -1;
    } else if (ang < 1024) {
        a = ang;
        sign = 1;
    } else {
        a = 2048 - ang;
        sign = 1;
    }
    return sign * (short)curve_table_lookup(a0, (short)a);
}
