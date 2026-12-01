struct EngineTurboBoostParams {
    char before_boost_curve_padding[148];
    short center[2];
    short height[2];
    char pad9C[8];
    int scale[2];
};

int engine_calc_turbo_boost(struct EngineTurboBoostParams *p, short a, short b)
{
    short in[2];
    int sum;
    int i;

    sum = 0;
    in[0] = a;
    in[1] = b;
    i = 0;
loop:
    if (p->height[i] != 0) {
        if (in[i] < p->center[i] * 2) {
            int d = in[i] - p->center[i];
            int *s = (int *)(i * 4 + (int)p);
            long long m;
            s += 41;
            m = (long long)(d * d / 4096) * *s;
            if (m < 0) m += 4095;
            sum += p->height[i] - (int)(m >> 12);
        }
    }
    i++;
    if (i < 2) goto loop;
    return sum + 4096;
}
