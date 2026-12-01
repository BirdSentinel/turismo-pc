int dot_long_short(int *v, short *s)
{
    int r;

    __asm__(
        "lh %0, 0(%2)\n\t"
        "lw $8, 0(%1)\n\t"
        "mult %0, $8\n\t"
        "lh $7, 2(%2)\n\t"
        "lw $3, 4(%1)\n\t"
        "mflo $6\n\t"
        "mfhi %0\n\t"
        "mult $7, $3\n\t"
        "lh %2, 4(%2)\n\t"
        "lw $3, 8(%1)\n\t"
        "mflo $7\n\t"
        "mfhi %1\n\t"
        "addu $6, $6, $7\n\t"
        "addu %0, %0, %1\n\t"
        "mult %2, $3\n\t"
        "sltu $3, $6, $7\n\t"
        "addu %0, %0, $3\n\t"
        "mflo $7\n\t"
        "mfhi %1\n\t"
        "addu $6, $6, $7\n\t"
        "addu %0, %0, %1\n\t"
        "sltu $3, $6, $7\n\t"
        "addu %0, %0, $3\n\t"
        "sll %0, %0, 20\n\t"
        "srl $6, $6, 12\n\t"
        "or %0, %0, $6"
        : "=&r"(r), "=r"(v), "=r"(s)
        : "1"(v), "2"(s)
        : "$3", "$6", "$7", "$8");
    return r;
}
