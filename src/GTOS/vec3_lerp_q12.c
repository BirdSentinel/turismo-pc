int vec3_lerp_q12(int *dst, int *a, int *b, int t)
{
    register int *out __asm__("$2");
    register int z __asm__("$12");

    __asm__ volatile (
        ".set noreorder\n\t"
        "lw $10, 0($5)\n\t"
        "lw $3, 0($6)\n\t"
        "addu %0, $4, $0\n\t"
        "subu $3, $3, $10\n\t"
        "mult $7, $3\n\t"
        "lw $11, 4($5)\n\t"
        "lw $3, 4($6)\n\t"
        "mflo $9\n\t"
        "mfhi $8\n\t"
        "srl $9, $9, 12\n\t"
        "subu $3, $3, $11\n\t"
        "mult $7, $3\n\t"
        "lw %1, 8($5)\n\t"
        "lw $3, 8($6)\n\t"
        "mflo $5\n\t"
        "mfhi $4\n\t"
        "srl $5, $5, 12\n\t"
        "subu $3, $3, %1\n\t"
        "mult $7, $3\n\t"
        "sll $8, $8, 20\n\t"
        "or $8, $8, $9\n\t"
        "addu $10, $10, $8\n\t"
        "sll $4, $4, 20\n\t"
        "or $4, $4, $5\n\t"
        "addu $11, $11, $4\n\t"
        "sw $10, 0(%0)\n\t"
        "sw $11, 4(%0)\n\t"
        "mflo $4\n\t"
        "mfhi $3\n\t"
        "srl $4, $4, 12\n\t"
        "sll $3, $3, 20\n\t"
        "or $3, $3, $4\n\t"
        "addu %1, %1, $3\n\t"
        ".set reorder"
        : "=r"(out), "=r"(z)
        :
        : "$3", "$4", "$5", "$8", "$9", "$10", "$11", "memory"
    );
    out[2] = z;
    return (int)out;
}
