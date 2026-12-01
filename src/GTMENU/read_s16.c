/* Reads a 16-bit value stored low byte first from page data. */
unsigned char *read_s16_le(unsigned char *p, short *value)
{
    union {
        unsigned char bytes[2];
        short value;
    } u;

    u.bytes[0] = *p++;
    u.bytes[1] = *p++;
    *value = u.value;
    return p;
}
