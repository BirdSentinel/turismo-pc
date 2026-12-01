#if defined(VERSION_US) || defined(VERSION_EU)
unsigned int timer_seed_west(void)
{
    volatile unsigned short *cnt = (volatile unsigned short *)0x1f801120;
    unsigned int v = *cnt;

    v ^= *cnt << 6;
    v ^= *cnt << 12;
    v ^= *cnt << 18;
    return v;
}
#endif
