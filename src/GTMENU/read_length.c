/* Reads a string length from page data: one byte, or when its top bit is set
   fifteen bits over two bytes, high byte first. */
unsigned char *read_length(unsigned char *src, unsigned short *len)
{
    unsigned int b = *src++;

    *len = b;
    if (b & 0x80) {
        unsigned int lo = *src++;
        *len = lo | ((b << 8) & 0x7f00);
    }
    return src;
}
