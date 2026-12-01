/* JP license title, test and frame tables in their original data order. */
#include "license_test_info.h"

extern const char g_lic_title_0_7[28];
extern const char g_lic_title_0_6[24];
extern const char g_lic_title_0_5[24];
extern const char g_lic_title_0_4[28];
extern const char g_lic_title_0_3[28];
extern const char g_lic_title_0_2[28];
extern const char g_lic_title_0_1[24];
extern const char g_lic_title_0_0[24];
extern const char g_lic_title_1_7[28];
extern const char g_lic_title_1_6[28];
extern const char g_lic_title_1_5[24];
extern const char g_lic_title_1_4[24];
extern const char g_lic_title_1_3[24];
extern const char g_lic_title_1_2[24];
extern const char g_lic_title_1_1[24];
extern const char g_lic_title_1_0[24];
extern const char g_lic_title_2_7[32];
extern const char g_lic_title_2_6[32];
extern const char g_lic_title_2_5[36];
extern const char g_lic_title_2_4[32];
extern const char g_lic_title_2_3[36];
extern const char g_lic_title_2_2[28];
extern const char g_lic_title_2_1[28];
extern const char g_lic_title_2_0[36];

static const char *g_lic_titles_b[9] = { g_lic_title_0_0, g_lic_title_0_1, g_lic_title_0_2, g_lic_title_0_3, g_lic_title_0_4, g_lic_title_0_5, g_lic_title_0_6, g_lic_title_0_7, 0 };
static const char *g_lic_titles_a[9] = { g_lic_title_1_0, g_lic_title_1_1, g_lic_title_1_2, g_lic_title_1_3, g_lic_title_1_4, g_lic_title_1_5, g_lic_title_1_6, g_lic_title_1_7, 0 };
static const char *g_lic_titles_ia[9] = { g_lic_title_2_0, g_lic_title_2_1, g_lic_title_2_2, g_lic_title_2_3, g_lic_title_2_4, g_lic_title_2_5, g_lic_title_2_6, g_lic_title_2_7, 0 };

#include "gtmain_license_tests.inc"

const char **g_gtmain_license_title_ptrs[3] = {
    g_lic_titles_b, g_lic_titles_a, g_lic_titles_ia,
};

struct Rect { short x, y, w, h; };
struct Rect g_gtmain_glyph_cache_vram_rect = { 384, 128, 64, 128 };
