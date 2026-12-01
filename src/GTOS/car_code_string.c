#ifndef VERSION_EU
extern unsigned char *g_gtos_sysdat_car_codes;

void *car_code_string(int a0)
{
    int off = a0 * 6 + 32;
    return g_gtos_sysdat_car_codes + off;
}
#endif
