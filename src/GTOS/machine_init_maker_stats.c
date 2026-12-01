extern unsigned char g_gtos_arcade_car_spec_stats_base[];

void machine_init_maker_stats(unsigned char *a0, int a1)
{
    int i = 0;
    unsigned char *q = a0 + 3;
    unsigned char *src = &g_gtos_arcade_car_spec_stats_base[a1 * 40];
    do {
        *a0 = 0;
        q[-2] = src[-2];
        a0 += 4;
        q[-1] = src[-1];
        i++;
        q[0] = src[0];
        src += 10;
        q += 4;
    } while (i < 4);
}
