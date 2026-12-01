void gte_set_translation(int *ctx, volatile int *v)
{
    int a, b;

    if (v == 0) {
        __asm__ volatile ("ctc2 $0, $5");
        __asm__ volatile ("ctc2 $0, $6");
        __asm__ volatile ("ctc2 $0, $7");
    } else {
        int x, y;

        x = v[0];
        y = v[1];
        __asm__ volatile ("ctc2 %0, $5" : : "r"(x));
        x = v[2];
        __asm__ volatile ("ctc2 %0, $6" : : "r"(y));
        __asm__ volatile (".set noreorder\n\tctc2 %0, $7\n\t.set reorder" : : "r"(x));
    }
    __asm__ volatile ("cfc2 %0, $5" : "=r"(a));
    __asm__ volatile ("cfc2 %0, $6" : "=r"(b));
    ctx[21] = a;
    __asm__ volatile ("cfc2 %0, $7" : "=r"(a));
    ctx[22] = b;
    ctx[23] = a;
}
