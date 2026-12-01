int fmt_emit_number(int (*putc_fn)(int), int flags, int width, int prec, int sign, const char *digits, int ndigits, int base);

int fmt_emit_octal(int (*putc_fn)(int), int flags, int width, int prec, unsigned long long val, int sign)
{
    char buf[32];
    int len = 1;
    int shift = 63;

    buf[0] = sign;
    sign = 0;
    for (; shift >= 0; shift -= 3) {
        int d = (int)(val >> shift) & 7;
        if (sign || d != 0) {
            sign = 1;
            buf[len++] = d + '0';
        }
    }
    return fmt_emit_number(putc_fn, flags, width, prec, buf[0], buf + 1, len - 1, 8);
}
