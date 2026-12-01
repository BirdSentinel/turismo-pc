int ai_clamp_control(int val, int ref, int base, int scale)
{
    val -= ref;
    if (val < -11380) {
        val = -11380;
    } else if (val > 11380) {
        val = 11380;
    }
    base += (scale * val) / 4096;
    if (base > 4096) {
        base = 4096;
    } else if (base < 0) {
        base = 0;
    }
    return base;
}
