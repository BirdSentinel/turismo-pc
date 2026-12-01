char *crt_getcwd(char *buf, int size);

char *crt_getcwd_default(char *buf)
{
    return crt_getcwd(buf, 0x7c);
}
