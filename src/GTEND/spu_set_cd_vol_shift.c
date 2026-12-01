extern short g_gtend_cd_audio_volume;

void spu_set_cd_vol_shift(int shift)
{
    register int x __asm__("$2") = g_gtend_cd_audio_volume;
    register short *spu __asm__("$3");
    int v;
    __asm__ volatile("" : "=r"(x) : "0"(x));
    spu = (short *)0x1f801c00;
    __asm__ volatile("" : "=r"(spu) : "0"(spu));
    v = x >> shift;
    spu[216] = v;
    spu[217] = v;
}
