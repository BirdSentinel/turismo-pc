int crt_strlen(const char *s);

int fmt_emit_string(int (*putc_fn)(int), int flags, int width, int prec, const char *s)
{
    int len;
    int lpad;
    int rpad;
    char padc;
    int i;
    int count;

    rpad = 0;
    lpad = 0;
    count = 0;
    len = crt_strlen(s);
    if (prec >= 0 && prec < len) {
        len = prec;
    }
    width -= len;
    if (width < 0) {
        width = 0;
    }
    if (!(flags & 1)) {
        lpad = width;
    } else {
        rpad = width;
    }
    padc = (flags & 4) ? '0' : ' ';
    for (i = 0; i < lpad; i++) {
        if (putc_fn(padc) < 0) {
            return -1;
        }
        count++;
    }
    for (i = 0; i < len; i++) {
        if (putc_fn(s[i]) < 0) {
            return -1;
        }
        count++;
    }
    for (i = 0; i < rpad; i++) {
        if (putc_fn(' ') < 0) {
            return -1;
        }
        count++;
    }
    return count;
}
