int fmt_emit_number(int (*putc_fn)(int), int flags, int width, int prec, int sign, const char *digits, int ndigits, int base);

int fmt_emit_hex(int (*putc_fn)(int), int flags, int width, int prec, unsigned long long val, int spec)
{
    char buf[32];
    const char *hex;
    int len;
    int shift;
    int started;

    len = 0;
    hex = (spec == 'x') ? "0123456789abcdef" : "0123456789ABCDEF";
    started = 0;
    for (shift = 60; shift >= 0; shift -= 4) {
        int d = (int)(val >> shift) & 15;
        if (started || d != 0) {
            started = 1;
            buf[len++] = hex[d];
        }
    }
    return fmt_emit_number(putc_fn, flags, width, prec, 0, buf, len, (spec == 'X') ? 17 : 16);
}
