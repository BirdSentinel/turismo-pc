extern unsigned char k_gtend_bin_to_bcd_table[];

unsigned int int_to_bcd(unsigned int number)
{
    int shift = 0;
    unsigned int res = 0;

    while (number != 0 && shift < 32) {
        unsigned int r = number % 100;
        register unsigned int b __asm__("$2") = k_gtend_bin_to_bcd_table[r];
        register unsigned int s __asm__("$5");
        number /= 100;
        s = b << shift;
        res |= s;
        shift += 8;
    }
    return res;
}
