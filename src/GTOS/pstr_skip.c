/* Step past count length-prefixed strings. */
char *pstr_skip(char *p, int count)
{
    while (count != 0) {
        count--;
        p += *(unsigned char *)p + 1;
    }
    return p;
}
