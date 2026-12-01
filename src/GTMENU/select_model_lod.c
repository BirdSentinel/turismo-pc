/* Picks a model's level of detail: the first level whose distance exceeds the squared
 * distance of pos, scaled by the field of view; -1 when beyond the last. */
typedef struct {
    unsigned short count;
    unsigned short pad;
    struct {
        int dist;
        void *model;
    } level[1];
} LodTable;

int select_model_lod(LodTable *tbl, int *pos, int fov_scale)
{
    register int x __asm__("$7");
    register int y __asm__("$3");
    register int z __asm__("$6");
    register int recip __asm__("$2");
    register int sum __asm__("$5");
    register int dist __asm__("$5");
    register int i __asm__("$6");
    int n;
    int *p;

    fov_scale >>= 4;
    __asm__ volatile (
        ".set noreorder\n\t"
        "div $0, %0, %1\n\t"
        ".set reorder"
        : : "r"(0x01000000), "r"(fov_scale)
    );
    x = pos[0];
    y = pos[1];
    z = pos[2];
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
    p = &tbl->level[0].dist;
    n = tbl->count;
    __asm__ volatile (
        ".set noreorder\n\t"
        "mfc2 %0, $25\n\t"
        "mfc2 %1, $26\n\t"
        "mfc2 %2, $27\n\t"
        "mflo %3\n\t"
        ".set reorder"
        : "=r"(x), "=r"(y), "=r"(z), "=r"(recip)
    );
    sum = x + y;
    __asm__("" : "=r"(sum) : "0"(sum));
    sum += z;
    dist = (int)(((long long)sum * (long long)recip) >> 12);
    for (i = 0; i < n; i++) {
        if (dist < *p) {
            return i;
        }
        p += 2;
    }
    return -1;
}
