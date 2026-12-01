extern short g_gtmain_spu_cd_volume;

void xa_set_cd_volume_shift(int shift)
{
    register int x __asm__("$2") = g_gtmain_spu_cd_volume;
    register short *spu __asm__("$3");
    int v;
    __asm__ volatile("" : "=r"(x) : "0"(x));
    spu = (short *)0x1f801c00;
    __asm__ volatile("" : "=r"(spu) : "0"(spu));
    v = x >> shift;
    spu[216] = v;
    spu[217] = v;
}
