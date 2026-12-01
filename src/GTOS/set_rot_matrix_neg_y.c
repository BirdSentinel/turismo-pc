/* Loads the GTE rotation matrix (control registers 0-4) from a packed MATRIX
   with its second row negated. */
void set_rot_matrix_neg_y(unsigned int *m)
{
    register unsigned int w1 __asm__("$3") = m[1];
    register unsigned int w0 __asm__("$5") = m[0];
    unsigned int w2, hi, lo;

    __asm__ volatile ("ctc2 %0, $0" : : "r"(w0));
    w1 ^= 0xffff0000;
    __asm__("" : "=r"(w1) : "0"(w1));
    w1 += 0x10000;
    __asm__ volatile ("ctc2 %0, $1" : : "r"(w1));
    w2 = m[2];
    hi = (-(w2 >> 16)) << 16;
    lo = w2 & 0xffff;
    __asm__("" : "=r"(lo) : "0"(lo));
    lo = (-lo) & 0xffff;
    w2 = lo | hi;
    __asm__ volatile ("ctc2 %0, $2" : : "r"(w2));
    {
        register unsigned int w4 __asm__("$3") = m[4];
        register unsigned int w3 __asm__("$4") = m[3];
        __asm__ volatile ("ctc2 %0, $3\n\tctc2 %1, $4" : : "r"(w3), "r"(w4));
    }
}
