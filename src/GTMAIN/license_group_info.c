struct LicenseProgress {
    unsigned char rank[24];
    unsigned char entry[3][8][8][28];
    unsigned char pad[0x2B4C];
    unsigned char group;
};

extern struct LicenseProgress g_gtmain_license_progress;
extern unsigned char g_gtmain_active_round_or_license_test;

#if defined(VERSION_US) || defined(VERSION_EU)
extern char *g_gtmain_lic_desc_ptrs[];
char **g_gtmain_license_title_ptrs[3] = {
    &g_gtmain_lic_desc_ptrs[0], &g_gtmain_lic_desc_ptrs[9], &g_gtmain_lic_desc_ptrs[18],
};
extern const char g_lic_class_ia[4], g_lic_class_a[4], g_lic_class_b[4];
short description_panel_rect[4] = { 8, 56, 312, 204 };
const char *k_gtmain_license_class_codes[3] = { g_lic_class_b, g_lic_class_a, g_lic_class_ia };

/* License menu display rectangles and class rank ranges. */
short g_gtmain_license_hdr_bar_rect[4] = { 0, 0, 320, 28 };
short g_gtmain_license_subhdr_rect[4] = { 0, 28, 320, 48 };
short g_gtmain_license_footer_rect[4] = { 0, 216, 320, 240 };
short g_gtmain_license_divider_line[4] = { 0, 41, 320, 41 };
short g_gtmain_license_at_btn_rect[4] = { 64, 209, 160, 225 };
short g_gtmain_license_mt_btn_rect[4] = { 160, 209, 256, 225 };

unsigned char g_gtmain_license_rank_base_idx[4] = { 0, 8, 16, 0 };
unsigned char g_gtmain_license_class_test_cnt[4] = { 8, 8, 8, 0 };
#else
extern const char g_lic_class_ia[4], g_lic_class_a[4], g_lic_class_b[4];
const char *k_gtmain_license_class_codes[3] = { g_lic_class_b, g_lic_class_a, g_lic_class_ia };
char g_gtmain_jp_license_title_buf[16] = "License IA-9";
char g_gtmain_jp_license_exam_title[20] = "License Examination";
asm("\t.globl g_gtmain_jp_license_exam_label\ng_gtmain_jp_license_exam_label = g_gtmain_jp_license_exam_title\n");

short g_gtmain_license_hdr_bar_rect[4] = { 0, 0, 320, 28 };
short g_gtmain_license_subhdr_rect[4] = { 0, 28, 320, 48 };
short g_gtmain_license_footer_rect[4] = { 0, 216, 320, 240 };
short g_gtmain_license_divider_line[4] = { 0, 41, 320, 41 };
short g_gtmain_license_at_btn_rect[4] = { 64, 209, 160, 225 };
short g_gtmain_license_mt_btn_rect[4] = { 160, 209, 256, 225 };

unsigned char g_gtmain_license_rank_base_idx[4] = { 0, 8, 16, 0 };
unsigned char g_gtmain_license_class_test_cnt[4] = { 8, 8, 8, 0 };
#endif

int license_group_test_count(void)
{
    return g_gtmain_license_class_test_cnt[g_gtmain_license_progress.group];
}

unsigned char *license_group_ranks(void)
{
    unsigned char *p = g_gtmain_license_progress.rank;
    return p + g_gtmain_license_rank_base_idx[g_gtmain_license_progress.group];
}

unsigned char *current_license_time_targets(void)
{
    return g_gtmain_license_progress.entry[g_gtmain_license_progress.group][g_gtmain_active_round_or_license_test][0];
}
