static unsigned char k_gtmain_bin_to_bcd_table[100] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 16, 17, 18, 19, 20, 21, 22, 23, 24,
    25, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 48, 49, 50, 51, 52, 53, 54, 55,
    56, 57, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 80, 81, 82, 83, 84, 85, 86,
    87, 88, 89, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 112, 113, 114, 115, 116, 117,
    118, 119, 120, 121, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 144, 145, 146, 147, 148,
    149, 150, 151, 152, 153,
};

unsigned int uint_to_bcd(unsigned int number)
{
    int shift = 0;
    unsigned int res = 0;

    while (number != 0 && shift < 32) {
        unsigned int r = number % 100;
        register unsigned int b __asm__("$2") = k_gtmain_bin_to_bcd_table[r];
        register unsigned int s __asm__("$5");
        number /= 100;
        s = b << shift;
        res |= s;
        shift += 8;
    }
    return res;
}
