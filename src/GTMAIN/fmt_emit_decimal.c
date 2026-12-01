extern unsigned long long k_gtmain_crt_pow10_u64_table[];
int fmt_emit_number(int (*putc_fn)(int), int flags, int width, int prec, int sign, const char *digits, int ndigits, int base);

int fmt_emit_decimal(int (*putc_fn)(int), int flags, int width, int prec, unsigned long long val, int sign, int is_fixed)
{
    char buf[32];
    int started;
    int len;
    int i;

    if (is_fixed != 0 && prec >= 0) {
        is_fixed = 18 - prec;
        if (is_fixed < 0) {
            is_fixed = 19;
        }
    } else {
        is_fixed = 19;
    }
    started = 0;
    len = 0;
    for (i = 0; i < 19; i++) {
        unsigned long long p10 = k_gtmain_crt_pow10_u64_table[i];
        int d;
        char c;

        for (d = 0; val >= p10; d++, val -= p10) {
        }
        c = d + '0';
        if (started || d != 0 || i == is_fixed) {
            if (i == is_fixed) {
                buf[len++] = c;
                c = '.';
            }
            buf[len++] = c;
            started = 1;
        }
    }
    return fmt_emit_number(putc_fn, flags, width, prec, (char)sign, buf, len, 10);
}
