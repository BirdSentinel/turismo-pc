int keyboard_grid_char(signed char a0, signed char a1)
{
    int r;
    if (a1 < 6) {
        int s = a1 << 4;
        int t;
        __asm__("" : "=r"(s) : "0"(s));
        t = a0 + 32;
        __asm__("" : "=r"(t) : "0"(t));
        r = s + t;
    } else {
        r = -1;
    }
    return r;
}
