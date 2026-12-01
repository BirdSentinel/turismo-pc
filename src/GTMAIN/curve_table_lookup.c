#include "gt_phys_math.h"

typedef struct {
    unsigned short n;
    signed char ext_lo;
    signed char ext_hi;
    short *x;
    short *y;
} CurveTable;

int curve_table_lookup(curve, x)
CurveTable *curve;
short x;
{
    unsigned short last;
    unsigned short hi;
    unsigned short lo;
    unsigned short i;
    short x0;
    short x1;
    short y0;
    short y1;
    int res;

    last = curve->n - 1;
    x1 = curve->x[last];
    x0 = curve->x[0];
    if (x <= x0) {
        x1 = curve->x[1];
        y0 = curve->y[0];
        y1 = curve->y[1];
        if (x != x0 && curve->ext_lo) {
            int t = y0;
            t = (t - y1) * (x - x1);
            if (t < 0) {
                t += 4095;
            }
            res = (short)(y1 + (((t >> 12) << 12) / (x0 - x1)));
        } else {
            return y0;
        }
        return res;
    }
    if (x1 <= x) {
        x0 = curve->x[last - 1];
        y0 = curve->y[last - 1];
        y1 = curve->y[last];
        if (x1 != x && curve->ext_hi) {
            int t = y1;
            t = (t - y0) * (x - x0);
            if (t < 0) {
                t += 4095;
            }
            res = (short)(y0 + (((t >> 12) << 12) / (x1 - x0)));
        } else {
            return y1;
        }
        return res;
    }

    hi = last;
    lo = 0;
    if (hi - lo >= 4) {
        do {
            i = (hi + lo) >> 1;
            if (x < curve->x[i]) {
                hi = i;
            } else if (x == curve->x[i]) {
                return curve->y[i];
            } else {
                lo = i;
            }
        } while (hi - lo >= 4);
    }

    if (lo == hi) {
        return curve->y[lo];
    }

    for (i = lo; i < hi; i++) {
        if (x < curve->x[i]) {
            break;
        }
    }

    x0 = curve->x[i - 1];
    x1 = curve->x[i];
    y0 = curve->y[i - 1];
    y1 = curve->y[i];
    if (x != x0) {
        int a = FMUL32(x - x0, y1);
        int t;
        {
            int q = x1;
            q = (q - x) * y0;
            if (q < 0) {
                q += 4095;
            }
            t = q >> 12;
        }
        res = (short)(((a + t) << 12) / (x1 - x0));
    } else {
        res = y0;
    }
    return res;
}
