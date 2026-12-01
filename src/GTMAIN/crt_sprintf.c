int crt_vsprintf(char *buf, const char *fmt, char *ap);

int crt_sprintf_gtos_alias(char *buf, const char *fmt, ...)
{
    char *ap = (char *)&fmt + sizeof(fmt);

    return crt_vsprintf(buf, fmt, ap);
}
