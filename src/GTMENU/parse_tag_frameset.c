unsigned char *read_s16_le(unsigned char *, short *);

unsigned char *parse_tag_frameset(int unused, unsigned char *p)
{
    short size_buf[4];
    int n1;
    int n2;
    int i;

    p++;
    n1 = *(signed char *)p++;
    n2 = *(signed char *)p;
    for (i = 0; i < n1; i++) {
        p = read_s16_le(p, size_buf);
    }
    for (i = 0; i < n2; i++) {
        p = read_s16_le(p, size_buf);
    }
    return p;
}
