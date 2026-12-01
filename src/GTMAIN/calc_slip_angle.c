/* A slip angle from a velocity's two components, with its weight: 0 below
   1138, 4096 from 11380, linear between (4096 = 1.0). */
int fixed_sqrt(int, int);
int atan2_long(int, int);

short calc_slip_angle(short *weight_out, int x, int y)
{
    int weight;
    int len;

    if (x < -11380 || x > 11380 || y < -11380 || y > 11380) {
        weight = 4096;
    } else {
        len = fixed_sqrt((y * y) / 4096 + (x * x) / 4096, 6);
        if (len >= 11380) {
            weight = 4096;
        } else if (len <= 1138) {
            weight = 0;
        } else {
            len -= 1138;
            len *= 1638;
            if (len < 0) {
                len += 4095;
            }
            weight = len >> 12;
        }
    }
    *weight_out = weight;
    return (weight != 0) ? atan2_long(-y, x) : 0;
}
