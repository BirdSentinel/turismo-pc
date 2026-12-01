int fmt_parse_uint(char **pp)
{
    char *p = *pp;
    int val = 0;
    int c;

    while ((unsigned int)((c = *(unsigned char *)p) - '0') < 10) {
        p++;
        val = val * 10 + ((char)c - '0');
    }
    *pp = p;
    return val;
}
