typedef struct {
    unsigned short count;
    char extrap_lo;
    char extrap_hi;
    int *xs;
    int *ys;
} EngineCurve;

#define Q12_MUL(a, b)                                               \
    ({                                                              \
        long long _p = (long long)(a) * (b);                        \
        if (_p < 0) {                                               \
            _p += 4095;                                             \
        }                                                           \
        (int)(_p >> 12);                                            \
    })

#define Q12_DIV(a, b) ((int)(((long long)(a) << 12) / (b)))

int eval_engine_curve(EngineCurve *c, int x)
{
    unsigned short idx;
    unsigned short lo;
    unsigned short hi;
    int x0;
    int x1;
    int y0;
    int y1;

    idx = c->count - 1;
    x0 = c->xs[0];
    x1 = c->xs[idx];

    if (x <= x0) {
        x1 = c->xs[1];
        y0 = c->ys[0];
        y1 = c->ys[1];
        if (x != x0) {
            if (c->extrap_lo != 0) {
                return y1 + Q12_DIV(Q12_MUL(y0 - y1, x - x1), x0 - x1);
            }
        }
        return y0;
    }

    hi = idx;
    if (x >= x1) {
        x0 = c->xs[idx - 1];
        y0 = c->ys[idx - 1];
        y1 = c->ys[idx];
        if (x1 != x) {
            if (c->extrap_hi != 0) {
                return y0 + Q12_DIV(Q12_MUL(y1 - y0, x - x0), x1 - x0);
            }
        }
        return y1;
    }

    lo = 0;
    if (hi - lo >= 4) {
        do {
            idx = (hi + lo) >> 1;
            if (x < c->xs[idx]) {
                hi = idx;
            } else if (x == c->xs[idx]) {
                return c->ys[idx];
            } else {
                lo = idx;
            }
        } while (hi - lo >= 4);
    }

    if (lo == hi) {
        return c->ys[lo];
    }

    for (idx = lo; idx < hi; idx++) {
        if (x < c->xs[idx]) {
            break;
        }
    }
    x0 = c->xs[idx - 1];
    x1 = c->xs[idx];
    y0 = c->ys[idx - 1];
    y1 = c->ys[idx];

    if (x != x0) {
        return Q12_DIV(Q12_MUL(x - x0, y1) + Q12_MUL(x1 - x, y0), x1 - x0);
    }
    return y0;
}
