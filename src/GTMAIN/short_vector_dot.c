int short_vector_dot(int *a0, int *a1)
{
    int v0;
    __asm__ volatile (
        "lw $2, 0(%1)\n\t"
        "lw $3, 4(%1)\n\t"
        "ctc2 $2, $16\n\t"
        "ctc2 $3, $17\n\t"
        "lwc2 $4, 0(%2)\n\t"
        "lwc2 $5, 4(%2)\n\t"
        "nop\n\t"
        "nop\n\t"
        ".word 0x4a4d6012\n\t"
        "mfc2 %0, $9"
        : "=r"(v0)
        : "r"(a0), "r"(a1)
        : "$2", "$3"
    );
    return v0;
}
