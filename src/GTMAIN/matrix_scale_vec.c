#include <sys/types.h>
#include <libgte.h>

void matrix_scale_vec(MATRIX *dst, MATRIX *src, SVECTOR *scale)
{
    register int factor __asm__("$7");
    register int xy __asm__("$2");
    register int zx __asm__("$3");
    register int high __asm__("$10");
    register int lastXY __asm__("$8");
    register int middle __asm__("$9");
    register int last __asm__("$5");

    factor = ((int *)scale)[0];
    xy = ((int *)src)[0];
    zx = ((int *)src)[1];
    high = xy >> 16;
    __asm__ volatile (".set noreorder
	mtc2 %0, $8\n\tmtc2 %1, $9\n\tmtc2 %2, $10\n\tmtc2 %3, $11
	.set reorder"
                      : : "r"(factor), "r"(xy), "r"(high), "r"(zx));
    zx >>= 16;
    factor >>= 16;
    __asm__ volatile ("nop\n\tnop\n\tc2 0x198003d");

    xy = ((int *)src)[2];
    lastXY = ((int *)src)[3];
    high = xy >> 16;
    __asm__ volatile ("swc2 $9, 0(%1)\n\tmfc2 %0, $10\n\tswc2 $11, 4(%1)"
                      : "=r"(middle) : "r"(dst) : "memory");
    __asm__ volatile (".set noreorder
	mtc2 %0, $8\n\tmtc2 %1, $9\n\tmtc2 %2, $10\n\tmtc2 %3, $11
	.set reorder"
                      : : "r"(factor), "r"(zx), "r"(xy), "r"(high));
    dst->m[0][1] = middle;
    zx = ((int *)scale)[1];
    __asm__ volatile ("nop\n\tnop\n\tc2 0x198003d");

    high = lastXY >> 16;
    last = ((int *)src)[4];
    __asm__ volatile ("mfc2 %0, $9\n\tswc2 $10, 8(%2)\n\tmfc2 %1, $11"
                      : "=r"(middle), "=r"(xy) : "r"(dst) : "memory");
    __asm__ volatile (".set noreorder
	mtc2 %0, $8\n\tmtc2 %1, $9\n\tmtc2 %2, $10\n\tmtc2 %3, $11
	.set reorder"
                      : : "r"(zx), "r"(lastXY), "r"(high), "r"(last));
    dst->m[1][0] = middle;
    dst->m[1][2] = xy;
    __asm__ volatile ("nop\n\tnop\n\tc2 0x198003d");

    __asm__ volatile ("swc2 $9, 12(%1)\n\tmfc2 %0, $10\n\tswc2 $11, 16(%1)"
                      : "=r"(middle) : "r"(dst) : "memory");
    dst->m[2][1] = middle;
}
