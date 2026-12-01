unsigned int gtos_state_checksum(const unsigned char *buf, unsigned int len)
{
    unsigned int sum = 0xaaaa;
    unsigned int crc = 0x3770;
    unsigned int i;

    for (i = 0; i < len; i++) {
        unsigned int b = buf[i];
        unsigned int j;
        sum += b;
        sum ^= b << 8;
        for (j = 0; j < 8; j++) {
            crc <<= 1;
            if (crc & 0x10000) {
                crc ^= 0x11021;
            }
            crc |= (b >> 7) & 1;
            b <<= 1;
        }
    }
    return (crc & 0xffff) | (sum << 16);
}
