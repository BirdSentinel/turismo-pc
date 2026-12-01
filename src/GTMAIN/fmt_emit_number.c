int fmt_emit_number(int (*putc_fn)(int), int flags, int width, int prec, char sign, const char *digits, int ndigits, int base)
{
    char prefix[8];
    int plen;
    int lpad;
    int zpad;
    int rpad;
    int i;
    int count;

    rpad = 0;
    plen = 0;
    lpad = 0;
    if (width < 0) {
        width = 0;
    }
    if (prec < 0) {
        prec = 1;
    }
    if (base <= 10) {
        if (sign != '-' && (flags & 2)) {
            sign = '+';
        }
        if (sign != 0) {
            prefix[plen++] = sign;
        }
    }
    if (flags & 16) {
        if (base >= 8) {
            prefix[plen++] = '0';
        }
        if (base >= 16) {
            prefix[plen++] = (base & 1) ? 'X' : 'x';
        }
    }
    zpad = prec - ndigits;
    if (zpad < 0) {
        zpad = 0;
    }
    if ((ndigits | zpad) == 0) {
        lpad = width;
        plen = 0;
    } else {
        {
            int t = width - (plen + ndigits);
            i = t - zpad;
        }
        if (i < 0) {
            zpad += i;
            if (zpad <= 0) {
                zpad = (ndigits == 0);
            }
        } else if (!(flags & 1)) {
            if (flags & 4) {
                zpad += i;
            } else {
                lpad = i;
            }
        } else {
            rpad = i;
        }
    }
    count = 0;
    for (i = 0; i < lpad; i++) {
        if (putc_fn(' ') < 0) {
            return -1;
        }
        count++;
    }
    for (i = 0; i < plen; i++) {
        if (putc_fn(prefix[i]) < 0) {
            return -1;
        }
        count++;
    }
    for (i = 0; i < zpad; i++) {
        if (putc_fn('0') < 0) {
            return -1;
        }
        count++;
    }
    for (i = 0; i < ndigits; i++) {
        if (putc_fn(digits[i]) < 0) {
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
