extern int printf();
long long __negdi2(long long);
unsigned long long __udivmoddi4(unsigned long long, unsigned long long, unsigned long long *);
long long __divdi3(long long u, long long v)
{
    int c;
    long long uu;
    long long vv;
    long long w;
    unsigned int ra;

    c = 0;
    if (v == 0) {
        __asm__ volatile ("move %0,$31" : "=r" (ra));
        printf("Division by Zero, called by %08X\n", ra);
        return 0;
    }
    uu = u;
    vv = v;
    if (uu < 0) {
        c = ~c;
        uu = __negdi2(uu);
    }
    if (vv < 0) {
        c = ~c;
        vv = __negdi2(vv);
    }
    w = __udivmoddi4(uu, vv, 0);
    if (c) {
        w = __negdi2(w);
    }
    return w;
}
