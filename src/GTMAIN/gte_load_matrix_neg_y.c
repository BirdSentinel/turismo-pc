void gte_load_matrix_neg_y(unsigned int *a0)
{
    unsigned int mask = 0xffff0000;
    unsigned int add = 0x10000;
    unsigned int v1 = a0[2];
    unsigned int a1 = a0[1];
    unsigned int a2 = a0[0];
    unsigned int a3 = a0[3];
    unsigned int r4 = a0[4];

    v1 = -v1;
    a1 = (a1 ^ mask) + add;
    if ((v1 & 0xffff) != 0) {
        v1 += add;
    }
    __asm__ volatile ("ctc2 %0, $0" : : "r"(a2));
    __asm__ volatile ("ctc2 %0, $1" : : "r"(a1));
    __asm__ volatile ("ctc2 %0, $2" : : "r"(v1));
    __asm__ volatile ("ctc2 %0, $3" : : "r"(a3));
    __asm__ volatile ("ctc2 %0, $4" : : "r"(r4));
}
asm("\t.globl\tgte_set_rot_neg_y\ngte_set_rot_neg_y = gte_load_matrix_neg_y\n");
