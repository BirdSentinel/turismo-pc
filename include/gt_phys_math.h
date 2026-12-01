#ifndef GT_PHYS_MATH_H
#define GT_PHYS_MATH_H

/* Truncating signed fixed-point multiplies using signed power-of-2 shifts. */
#define FMUL(a, b) ({ long long _p = (long long)(a) * (long long)(b); if (_p < 0) _p += 4095; (int)(_p >> 12); })
#define FMUL_16(a, b) ({ long long _p = (long long)(a) * (long long)(b); if (_p < 0) _p += 65535; (int)(_p >> 16); })
#define FMUL32(a, b) ({ int _p = (a) * (b); if (_p < 0) _p += 4095; _p >> 12; })
#define FMUL32_16(a, b) ({ int _p = (a) * (b); if (_p < 0) _p += 65535; _p >> 16; })

static inline int gt_in_sym_limit(int v, int lim)
{
    return ((-lim - v) ^ ((lim - 1) - v)) <= 0;
}

#endif
