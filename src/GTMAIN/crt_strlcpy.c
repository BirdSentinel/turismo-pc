/* Copies src, its terminator included, into dst, copying at most size bytes. */
int crt_memcpy();
int crt_strlen();

void crt_strlcpy(int dst, int src, int size)
{
    int from;
    int len;

    from = src;
    len = crt_strlen(from) + 1;
    if ((unsigned char)((unsigned int)size < len) != 0) {
        len = size;
    }
    crt_memcpy(dst, from, len);
}
