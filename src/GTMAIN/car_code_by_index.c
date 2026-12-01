extern unsigned char *g_gtmain_sysdat_car_codes;

void *car_code_by_index(int a0)
{
    int off = a0 * 6 + 32;
    return g_gtmain_sysdat_car_codes + off;
}
