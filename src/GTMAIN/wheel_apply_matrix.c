struct Ctx {
    char lead_padding[884];
    short m0[38];
    short m1[10];
};
void gtmain_matrix_mul(short *, short *, short *);

void wheel_apply_matrix(struct Ctx *a0, int a1)
{
    register struct Ctx *p __asm__("$2") = a0;
    register short *dst __asm__("$6") = p->m1;
    register int v1 __asm__("$3") = p->m1[2];
    register int v4 __asm__("$4") = p->m1[5];
    register int v7 __asm__("$7") = p->m1[8];
    __asm__ volatile (
        ".set noreorder\n\t"
        "mtc2 %3, $8\n\t"
        "mtc2 %0, $9\n\t"
        "mtc2 %1, $10\n\t"
        "mtc2 %2, $11\n\t"
        "nop\n\t"
        "nop\n\t"
        ".word 0x4b98003d\n\t"
        "mfc2 %0, $9\n\t"
        "mfc2 %1, $10\n\t"
        "mfc2 %2, $11\n\t"
        ".set reorder"
        : "=r"(v1), "=r"(v4), "=r"(v7)
        : "r"(a1), "0"(v1), "1"(v4), "2"(v7)
    );
    p->m1[5] = v4;
    p->m1[2] = v1;
    p->m1[8] = v7;
    gtmain_matrix_mul(dst, p->m0, dst);
}
asm("\t.globl\twheel_apply_aspect\nwheel_apply_aspect = wheel_apply_matrix\n");
