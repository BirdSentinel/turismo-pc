/* In: yaw, pitch, roll (4096 per turn). Out: 3x3 rotation, 4.12. Uses: gt_sin_tbl, GTE rotation and vector registers. */
extern short gt_sin_tbl[];

void rotation_from_yxz(short *out, int yaw, int pitch, int roll)
{
    register int yaw_work __asm__("$5") = (yaw & 0x0fff) << 1;
    register int pitch_work __asm__("$6") = pitch;
    register int roll_work __asm__("$7") = roll;
    register short *tbl __asm__("$3");

    __asm__("" : "=r"(yaw_work) : "0"(yaw_work));
    tbl = gt_sin_tbl;
    __asm__ volatile (
        ".set noreorder\n\t"
        "andi %1, %1, 0x0fff\n\t"
        "sll %1, %1, 1\n\t"
        "addu %1, %1, %3\n\t"
        "addu %0, %0, %3\n\t"
        "lh $12, 0(%1)\n\t"
        "lh $8, 0(%0)\n\t"
        "subu $9, $0, $12\n\t"
        "mult $8, $9\n\t"
        "lh $11, 2048(%0)\n\t"
        "lh $10, 2048(%1)\n\t"
        "mflo $2\n\t"
        "sra $2, $2, 12\n\t"
        "nop\n\t"
        "mult $11, $9\n\t"
        "andi %2, %2, 0x0fff\n\t"
        "sll %2, %2, 1\n\t"
        "addu %2, %2, %3\n\t"
        "lh %3, 0(%2)\n\t"
        "lh $9, 2048(%2)\n\t"
        "mflo %0\n\t"
        "sra %0, %0, 12\n\t"
        "andi $2, $2, 0xffff\n\t"
        "mult $8, $10\n\t"
        "sll %1, $10, 16\n\t"
        "subu $8, $0, $8\n\t"
        "andi %2, $9, 0xffff\n\t"
        "ctc2 $11, $0\n\t"
        "ctc2 $2, $1\n\t"
        "ctc2 %1, $2\n\t"
        "ctc2 $8, $3\n\t"
        "ctc2 %0, $4\n\t"
        "mtc2 %2, $0\n\t"
        "mtc2 %3, $1\n\t"
        "subu %3, $0, %3\n\t"
        "andi %3, %3, 0xffff\n\t"
        "nop\n\t"
        "nop\n\t"
        ".word 0x4a486012\n\t"
        "mtc2 %3, $2\n\t"
        "mtc2 $9, $3\n\t"
        "mflo $2\n\t"
        "sra $2, $2, 12\n\t"
        "sh $2, 4(%8)\n\t"
        "mult $11, $10\n\t"
        "mfc2 $2, $9\n\t"
        "mfc2 %3, $10\n\t"
        "mfc2 %0, $11\n\t"
        "sh $2, 0(%8)\n\t"
        "sh %3, 6(%8)\n\t"
        "nop\n\t"
        "nop\n\t"
        ".word 0x4a48e012\n\t"
        "sh %0, 12(%8)\n\t"
        "sh $12, 10(%8)\n\t"
        "mflo $2\n\t"
        "sra $2, $2, 12\n\t"
        "sh $2, 16(%8)\n\t"
        "mfc2 $2, $9\n\t"
        "mfc2 %3, $10\n\t"
        "mfc2 %0, $11\n\t"
        "sh $2, 2(%8)\n\t"
        "sh %3, 8(%8)\n\t"
        ".set reorder"
        : "=r"(yaw_work), "=r"(pitch_work), "=r"(roll_work), "=r"(tbl)
        : "0"(yaw_work), "1"(pitch_work), "2"(roll_work), "3"(tbl), "r"(out)
        : "$2", "$8", "$9", "$10", "$11", "$12", "memory"
    );
    out[7] = yaw_work;
}
