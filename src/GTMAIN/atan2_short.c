extern short k_gtmain_atan_q12_table[];
extern signed char k_gtmain_atan2_octant_sign_mask[];
extern short k_gtmain_atan2_octant_angle_off[];

int atan2_short(int a0, int a1)
{
    int ay;
    register int ax __asm__("$3");
    int num, den;
    int q;
    int oct;
    int off, xmask;

    a1 = (short)a1;
    a0 = (short)a0;
    if ((a1 | a0) == 0) {
        return 0;
    }
    ay = a1;
    if (ay < 0) ay = -ay;
    ax = a0;
    if (ax < 0) ax = -ax;
    if (ay >= ax) {
        den = ay;
        num = ax << 12;
    } else {
        num = ay << 12;
        den = ax;
    }
    __asm__ volatile ("div $0, %0, %1" : : "r"(num), "r"(den));
    oct = 0;
    __asm__("" : "=r"(oct) : "0"(oct));
    if (a0 < 0) oct = 4;
    if (a1 < 0) oct |= 2;
    {
        register int lt __asm__("$2") = (ay < ax);
        if (lt) oct |= 1;
    }
    {
        register int idx __asm__("$2") = oct << 1;
        register short *tbl __asm__("$3");
        int v;
        __asm__("" : "=r"(idx) : "0"(idx));
        tbl = k_gtmain_atan_q12_table;
        off = *(short *)((char *)k_gtmain_atan2_octant_angle_off + idx);
        xmask = k_gtmain_atan2_octant_sign_mask[oct];
        __asm__ volatile ("mflo %0" : "=r"(q));
        v = tbl[q];
        __asm__("" : "=r"(v) : "0"(v));
        return (short)((v ^ xmask) + off);
    }
}
