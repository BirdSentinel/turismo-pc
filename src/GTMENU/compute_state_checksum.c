/* The saved state's checksum: a CRC-16 with the CCITT polynomial (seed 0x3770) in
   the low half, an add-and-xor sum of the bytes (seed 0xaaaa) in the high half. */
unsigned int compute_state_checksum(const unsigned char *data, unsigned int size)
{
    unsigned int sum = 0xaaaa;
    unsigned int crc = 0x3770;
    unsigned int i;

    for (i = 0; i < size; i++) {
        unsigned int b = data[i];
        unsigned int bit;

        sum += b;
        sum ^= b << 8;
        for (bit = 0; bit < 8; bit++) {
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
