void spu_set_cd_audio_enable(int en)
{
    register unsigned short *spu __asm__("$5") = (unsigned short *)0x1f801c00;
    unsigned int v;
    unsigned int out;
    __asm__("" : "=r"(spu) : "0"(spu));
    v = spu[213];
    out = v & 0xfffe;
    if (en != 0) {
        out = v | 1;
    }
    spu[213] = out;
}
