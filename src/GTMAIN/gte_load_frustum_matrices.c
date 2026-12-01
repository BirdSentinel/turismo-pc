void gte_load_frustum_matrices(unsigned int *a0)
{
    register unsigned int v0 __asm__("$2");
    register unsigned int v1 __asm__("$3");

    v0 = a0[29];
    v1 = a0[30];
    __asm__ volatile ("ctc2 %0, $8" : : "r"(v0));
    v0 = a0[31];
    __asm__ volatile ("ctc2 %0, $9" : : "r"(v1));
    v1 = a0[32];
    __asm__ volatile ("ctc2 %0, $10" : : "r"(v0));
    v0 = a0[33];
    __asm__ volatile ("ctc2 %0, $11" : : "r"(v1));
    __asm__ volatile ("ctc2 %0, $12" : : "r"(v0));

    v0 = a0[34];
    v1 = a0[35];
    __asm__ volatile ("ctc2 %0, $16" : : "r"(v0));
    v0 = a0[36];
    __asm__ volatile ("ctc2 %0, $17" : : "r"(v1));
    v1 = a0[37];
    __asm__ volatile ("ctc2 %0, $18" : : "r"(v0));
    v0 = a0[38];
    __asm__ volatile ("ctc2 %0, $19" : : "r"(v1));
    __asm__ volatile ("ctc2 %0, $20" : : "r"(v0));
}
asm("\t.globl\tgte_load_clip_planes\ngte_load_clip_planes = gte_load_frustum_matrices\n");
