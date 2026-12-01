void format_credit_amount(int n, char *s)
{
    char buf[32];
    int len;
    int cnt;
    int neg;
    int i;
    int q;

    len = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
    cnt = 0;
#else
    cnt = 2;
#endif
    neg = 0;
    if (n < 0) {
        n = -n;
        neg = 1;
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    if (n == 0) {
        *s++ = '0';
    } else
#else
    if (n != 0)
#endif
    {
        q = n / 10;
        for (i = 0; i < 16; i++) {
            buf[len++] = n + '0' - q * 10;
            n /= 10;
            q = n / 10;
            if (n == 0)
                break;
            if (++cnt >= 3) {
                cnt = 0;
                buf[len++] = ',';
            }
        }
        if (neg)
            *s++ = '-';
        for (i = len - 1; i >= 0; i--)
            *s++ = buf[i];
#if !defined(VERSION_US) && !defined(VERSION_EU)
        *s++ = '0';
#endif
    }
#if !defined(VERSION_US) && !defined(VERSION_EU)
    *s++ = '0';
#endif
    *s = 0;
}
