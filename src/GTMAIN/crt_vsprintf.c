extern char *g_gtmain_sprintf_cursor;
int fmt_buf_putc(int c);
int fmt_vformat(int (*fn)(int), const char *fmt, char *ap);

int crt_vsprintf(char *buf, const char *fmt, char *ap)
{
    int n;

    g_gtmain_sprintf_cursor = buf;
    n = fmt_vformat(fmt_buf_putc, fmt, ap);
    buf[n] = 0;
    return n;
}
