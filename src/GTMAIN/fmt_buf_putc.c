extern int g_gtmain_sprintf_cursor;

int fmt_buf_putc(int ch)
{
    int v1;

    v1 = g_gtmain_sprintf_cursor;
    g_gtmain_sprintf_cursor = v1 + 1;
    *(char *)v1 = ch;
    return 0;
}
