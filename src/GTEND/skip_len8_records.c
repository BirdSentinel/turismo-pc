/* Steps past count records, each a length byte and that many bytes. */

char *skip_len8_records(char *p, int count)
{
    while (count != 0) {
        count--;
        p += *(unsigned char *)p + 1;
    }
    return p;
}
