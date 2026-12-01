extern char *g_gtmain_lic_desc_ptrs[];
extern unsigned short g_gtmain_license_desc_b_offsets[], g_gtmain_license_desc_a_offsets[], g_gtmain_license_desc_ia_offsets[];
extern char g_gtmain_license_desc_text_base[];
void reset_license_scroll(void);

void init_license_screen_west(void)
{
    int i, j;

    reset_license_scroll();
    j = 0;
    for (i = 0; i < 8; i++) {
        g_gtmain_lic_desc_ptrs[j] = g_gtmain_license_desc_text_base + g_gtmain_license_desc_b_offsets[i];
        g_gtmain_lic_desc_ptrs[j++] += 2;
    }
    g_gtmain_lic_desc_ptrs[j++] = 0;

    for (i = 0; i < 8; i++) {
        g_gtmain_lic_desc_ptrs[j] = g_gtmain_license_desc_text_base + g_gtmain_license_desc_a_offsets[i];
        g_gtmain_lic_desc_ptrs[j++] += 2;
    }
    g_gtmain_lic_desc_ptrs[j++] = 0;

    for (i = 0; i < 8; i++) {
        g_gtmain_lic_desc_ptrs[j] = g_gtmain_license_desc_text_base + g_gtmain_license_desc_ia_offsets[i];
        g_gtmain_lic_desc_ptrs[j++] += 2;
    }
    g_gtmain_lic_desc_ptrs[j++] = 0;
}
