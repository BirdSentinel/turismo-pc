/* Matrix library: loads the GTE rotation matrix from a packed MATRIX with its second row negated. */
void gte_set_rot_neg_y(unsigned int *m)
{
    unsigned int mask = 0xffff0000;
    unsigned int one = 0x10000;
    unsigned int w2 = m[2];
    unsigned int w1 = m[1];
    unsigned int w0 = m[0];
    unsigned int w3 = m[3];
    unsigned int w4 = m[4];

    w2 = -w2;
    w1 = (w1 ^ mask) + one;
    if ((w2 & 0xffff) != 0) {
        w2 += one;
    }
    __asm__ volatile ("ctc2 %0, $0" : : "r"(w0));
    __asm__ volatile ("ctc2 %0, $1" : : "r"(w1));
    __asm__ volatile ("ctc2 %0, $2" : : "r"(w2));
    __asm__ volatile ("ctc2 %0, $3" : : "r"(w3));
    __asm__ volatile ("ctc2 %0, $4" : : "r"(w4));
}
