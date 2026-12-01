/* The checksum stored with saved game data, replays and the sound state: a
   CRC-16 (polynomial 0x1021) of the bytes in the low half and an add-and-XOR
   sum of them in the high half. */
unsigned int compute_edc_checksum(unsigned char *data, unsigned int size)
{
    unsigned int sum = 0xaaaa;
    unsigned int crc = 0x3770;
    unsigned int i;

    for (i = 0; i < size; i++) {
        unsigned int b = data[i];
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
asm("\t.globl\tcalc_edc\ncalc_edc = compute_edc_checksum\n");
