int fmt_emit_string(int (*putc_fn)(int), int flags, int width, int prec, const char *s);
int fmt_emit_decimal(int (*putc_fn)(int), int flags, int width, int prec, unsigned long long val, int sign, int is_fixed);
int fmt_emit_octal(int (*putc_fn)(int), int flags, int width, int prec, unsigned long long val, int sign);
int fmt_emit_hex(int (*putc_fn)(int), int flags, int width, int prec, unsigned long long val, int spec);
int fmt_parse_uint(char **pp);

int fmt_vformat(int (*putc_fn)(int), char *fmt, char *ap)
{
    int count;
    char c;
    char *save_fmt;
    int flags;
    int width;
    int prec;
    int len_mod;

    count = 0;
    while ((c = *fmt++) != 0) {
        int dbl_pct = (c == '%');
        if (*fmt == '%') {
            dbl_pct &= 1;
        } else {
            dbl_pct = 0;
        }
        if (c != '%' || dbl_pct) {
            fmt += dbl_pct;
            if (putc_fn(c) != 0) {
                return -1;
            }
            count++;
            continue;
        }
        flags = 0;
        save_fmt = fmt;
        for (;;) {
            c = *fmt;
            switch ((char)c) {
            case '-': flags |= 1; break;
            case '+': flags |= 2; break;
            case '0': flags |= 4; break;
            case ' ': flags |= 8; break;
            case '#': flags |= 16; break;
            default: goto end_flags;
            }
            fmt++;
        }
    end_flags:
        width = -1;
        if (c >= '0' && c <= '9') {
            width = fmt_parse_uint(&fmt);
            c = *fmt;
        } else if (c == '*') {
            width = *(int *)ap;
            ap += 4;
            fmt++;
            c = *fmt;
        }
        prec = -1;
        if (c == '.') {
            fmt++;
            c = *fmt;
            if (c >= '0' && c <= '9') {
                prec = fmt_parse_uint(&fmt);
            } else if (c == '*') {
                width = *(int *)ap;
                ap += 4;
                fmt++;
            }
        }
        switch (*fmt++) {
        case 'h': len_mod = 1; break;
        case 'l': len_mod = 2; break;
        case 'L': len_mod = 3; break;
        default: fmt--; len_mod = 0; break;
        }
        c = *fmt++;
        switch (c) {
        case 'd':
        case 'i':
        case 'o':
        case 't':
        case 'u':
        case 'x':
        case 'X':
        {
            long long sval;
            unsigned long long uval;
            int sign;
            int n;

            switch (len_mod) {
            case 1:
                sval = *(short *)ap;
                ap += 4;
                uval = sval & 0xffffULL;
                break;
            case 3:
                sval = *(long long *)ap;
                ap += 8;
                uval = sval;
                break;
            default:
                sval = *(int *)ap;
                ap += 4;
                uval = sval & 0xffffffffULL;
                break;
            }
            sign = 0;
            if (sval < 0 && (c == 'd' || c == 'i' || c == 't')) {
                uval = -sval;
                sign = '-';
            }
            switch (c) {
            case 'd':
            case 'u':
                n = fmt_emit_decimal(putc_fn, flags, width, prec, uval, sign, 0);
                break;
            case 't':
                n = fmt_emit_decimal(putc_fn, flags, width, prec, uval, sign, 1);
                break;
            case 'i':
            case 'o':
                n = fmt_emit_octal(putc_fn, flags, width, prec, uval, sign);
                break;
            case 'x':
            case 'X':
                n = fmt_emit_hex(putc_fn, flags, width, prec, uval, c);
                break;
            default:
                n = 0;
                break;
            }
            if (n < 0) {
                return -1;
            }
            count += n;
            break;
        }
        case 'e':
        case 'E':
        case 'f':
        case 'g':
        case 'G':
            if (len_mod < 2) {
                ap += 4;
            } else {
                ap += 8;
            }
            break;
        case 'n':
        case 'p':
            ap += 4;
            break;
        case 'c':
            if (putc_fn(*(char *)ap) < 0) {
                return -1;
            }
            ap += 4;
            count++;
            break;
        case 's':
        {
            int n = fmt_emit_string(putc_fn, flags, width, prec, *(char **)ap);
            if (n < 0) {
                return -1;
            }
            ap += 4;
            count += n;
            break;
        }
        default:
            fmt = save_fmt;
            break;
        }
    }
    return count;
}
