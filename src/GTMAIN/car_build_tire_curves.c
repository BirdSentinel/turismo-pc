typedef struct {
    short count;
    char flags;
    char mode;
    short *axis;
    short *values;
} CurveSamples;

void car_build_tire_curves(unsigned char *x0, unsigned char *y0,
                  unsigned char *z0, unsigned char *w0, int n,
                  unsigned char *x1, unsigned char *y1,
                  unsigned char *z1, unsigned char *w1, int m,
                  CurveSamples *y, CurveSamples *z, CurveSamples *w,
                  short *axis, short *ys, short *zs, short *ws,
                  short *peak0, short *peak1)
{
    int i, j, reverseOffset, forwardOffset;
    int max;
    short value;

    max = 0;
    x0[0] = 0;
    y0[0] = 0;
    x1[0] = 0;
    y1[0] = 0;
    *peak0 = 0;
    for (i = 0; i < n; i++) {
        reverseOffset = i + 1;
        j = n - reverseOffset;
        axis[j] = (-x0[i] * 4096) / 255;
        value = ys[j] = (y0[i] << 12) / 200;
        if (max < value) {
            max = value;
            *peak0 = axis[j];
        }
        zs[j] = (z0[i] << 12) / 200;
        ws[j] = (w0[i] << 12) / 200;
    }

    max = 0;
    *peak1 = 0;
    for (i = 0; i < m; i++) {
        forwardOffset = i - 1;
        j = n + forwardOffset;
        axis[j] = (x1[i] << 12) / 255;
        value = ys[j] = (y1[i] << 12) / 200;
        if (max < value) {
            max = value;
            *peak1 = axis[j];
        }
        zs[j] = (z1[i] << 12) / 200;
        ws[j] = (w1[i] << 12) / 200;
    }

    y->count = n + m - 1;
    y->flags = 0;
    y->mode = 0;
    y->axis = axis;
    y->values = ys;
    z->count = n + m - 1;
    z->flags = 0;
    z->mode = 0;
    z->axis = axis;
    z->values = zs;
    w->count = n + m - 1;
    w->flags = 0;
    w->mode = 0;
    w->axis = axis;
    w->values = ws;
}
