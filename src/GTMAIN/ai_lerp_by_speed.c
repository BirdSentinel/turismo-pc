/* Interpolates between two of a computer driver's parameters by speed. */

/* rate is 4.12 fixed point per unit of speed; the blend saturates at 1.0 (4096). */
typedef struct {
    char pad[14];
    unsigned short rate;
    int from;
    int to;
} AiParams;

int ai_lerp_by_speed(AiParams *p, int speed)
{
    long long prod;
    int frac;
    if (speed <= 0) {
        return p->from;
    }
    prod = (long long)(short)p->rate * (long long)speed;
    if (prod < 0) {
        prod += 4095;
    }
    frac = prod >> 12;
    if (frac >= 4096) {
        return p->to;
    }
    {
        long long scaled_delta = (long long)frac * (p->to - p->from);
        if (scaled_delta < 0) {
            scaled_delta += 4095;
        }
        return p->from + (int)(scaled_delta >> 12);
    }
}
