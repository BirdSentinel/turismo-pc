/* Car code table: the code string of entry idx (6-byte entries after a 32-byte header). */
#ifdef VERSION_EU
extern unsigned char *g_gtos_sysdat_car_codes;

void *car_code_string(int idx)
{
    int off = idx * 6 + 32;
    return g_gtos_sysdat_car_codes + off;
}
#endif
