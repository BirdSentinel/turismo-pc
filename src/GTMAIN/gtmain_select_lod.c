#include "model_lod.h"

int gtmain_select_lod(ModelLodTable *a0, int *a1, int a2)
{
    register int x __asm__("$7");
    register int y __asm__("$3");
    register int z __asm__("$6");
    register int scale __asm__("$2");
    register int sum __asm__("$5");
    register int dist __asm__("$5");
    register int i __asm__("$6");
    int n;
    int *p;

    a2 >>= 4;
    __asm__ volatile (
        ".set noreorder\n\t"
        "div $0, %0, %1\n\t"
        ".set reorder"
        : : "r"(0x01000000), "r"(a2)
    );
    x = a1[0];
    y = a1[1];
    z = a1[2];
    x >>= 14;
    y >>= 14;
    z >>= 14;
    __asm__ volatile (
        ".set noreorder\n\t"
        "mtc2 %0, $9\n\t"
        "mtc2 %1, $10\n\t"
        "mtc2 %2, $11\n\t"
        "nop\n\t"
        "nop\n\t"
        ".word 0x4aa00428\n\t"
        ".set reorder"
        : : "r"(x), "r"(y), "r"(z)
    );
    p = &a0->lods[0].dist;
    n = a0->count;
    __asm__ volatile (
        ".set noreorder\n\t"
        "mfc2 %0, $25\n\t"
        "mfc2 %1, $26\n\t"
        "mfc2 %2, $27\n\t"
        "mflo %3\n\t"
        ".set reorder"
        : "=r"(x), "=r"(y), "=r"(z), "=r"(scale)
    );
    sum = x + y;
    __asm__("" : "=r"(sum) : "0"(sum));
    sum += z;
    dist = (int)(((long long)sum * (long long)scale) >> 12);
    for (i = 0; i < n; i++) {
        if (dist < *p) {
            return i;
        }
        p += 2;
    }
    return -1;
}
asm("\t.globl\tselect_lod\nselect_lod = gtmain_select_lod\n");
