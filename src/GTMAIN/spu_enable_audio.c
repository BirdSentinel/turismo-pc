#if defined(VERSION_US) || defined(VERSION_EU)
extern unsigned char g_gtmain_west_bgm_volume;
extern unsigned char g_gtmain_west_sfx_volume;
extern int g_sfx_master_volume;
extern short g_gtmain_spu_cd_volume_us;

void spu_enable_audio_west(void)
{
    unsigned short *spu;

    g_sfx_master_volume = (g_gtmain_west_sfx_volume << 14) / 255;
    g_gtmain_spu_cd_volume_us = (g_gtmain_west_bgm_volume * 32767) / 255;
    /* kept: the plain form compiles differently; cause not established */
    __asm__ __volatile__("");
    spu = (volatile unsigned short *)0x1F801C00;
    __asm__("" : "=r"(spu) : "0"(spu));
    spu[213] = (spu[213] & ~4) | 1;
}
#else
extern short g_gtmain_spu_cd_volume;

void spu_enable_audio(void)
{
    volatile unsigned short *spu = (volatile unsigned short *)0x1F801C00;

    /* kept: the plain form compiles differently; cause not established */
    __asm__("" : "=r"(spu) : "0"(spu));
    g_gtmain_spu_cd_volume = 0x7FFF;
    spu[213] = (spu[213] & ~4) | 1;
}
#endif
