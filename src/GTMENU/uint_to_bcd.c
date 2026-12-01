extern unsigned char k_boot_bin_to_bcd_table[];

unsigned int uint_to_bcd(unsigned int decimal)
{
    int shift = 0;
    unsigned int res = 0;

    while (decimal != 0 && shift < 32) {
        unsigned int r = decimal % 100;
        register unsigned int b __asm__("$2") = k_boot_bin_to_bcd_table[r];
        register unsigned int s __asm__("$5");
        decimal /= 100;
        s = b << shift;
        res |= s;
        shift += 8;
    }
    return res;
}
