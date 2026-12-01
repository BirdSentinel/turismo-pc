void gtmain_set_rot_matrix_neg_y(unsigned int *a0)
{
    register unsigned int w1 __asm__("$3") = a0[1];
    register unsigned int w0 __asm__("$5") = a0[0];
    unsigned int w2, hi, lo;

    __asm__ volatile ("ctc2 %0, $0" : : "r"(w0));
    w1 ^= 0xffff0000;
    __asm__("" : "=r"(w1) : "0"(w1));
    w1 += 0x10000;
    __asm__ volatile ("ctc2 %0, $1" : : "r"(w1));
    w2 = a0[2];
    hi = (-(w2 >> 16)) << 16;
    lo = w2 & 0xffff;
    __asm__("" : "=r"(lo) : "0"(lo));
    lo = (-lo) & 0xffff;
    w2 = lo | hi;
    __asm__ volatile ("ctc2 %0, $2" : : "r"(w2));
    {
        register unsigned int w4 __asm__("$3") = a0[4];
        register unsigned int w3 __asm__("$4") = a0[3];
        __asm__ volatile ("ctc2 %0, $3\n\tctc2 %1, $4" : : "r"(w3), "r"(w4));
    }
}
asm("\t.globl\tset_rot_matrix_neg_y\nset_rot_matrix_neg_y = gtmain_set_rot_matrix_neg_y\n");
