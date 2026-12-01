/* Ranking screen course-name lists, and the menu colours: a palette entry packed as 0xBBGGRR, scaled by level out of 255. */
extern const char result_course_testline[], result_course_mountain[], result_course_short[];
extern const char result_course_shortway[], result_course_autumn[], result_course_test_in2[];
extern const char result_course_highway[], result_course_circuit[];
extern const char result_course_hifi_shortway[], result_course_hifi_highway[], result_course_hifi_outbahn[];
static const char *result_courses[] = {
    result_course_testline, result_course_mountain, result_course_short, result_course_shortway,
    result_course_autumn, result_course_test_in2, result_course_highway, result_course_circuit, 0,
};
static const char *result_hifi_courses[] = {
    result_course_hifi_shortway, result_course_hifi_highway, result_course_hifi_outbahn, 0,
};
asm("\t.globl k_gtmain_ranking_course_names\nk_gtmain_ranking_course_names = result_courses\n"
    "\t.globl k_gtmain_ranking_hifi_course_names\nk_gtmain_ranking_hifi_course_names = result_hifi_courses\n");

static unsigned char k_gtmain_ui_color_palette_rgb[80] = {
    209, 79, 0, 45, 45, 45, 209, 209, 0, 255, 255, 255, 255, 0, 0, 40, 76, 220, 166,
    228, 244, 154, 121, 184, 45, 45, 45, 209, 79, 0, 60, 56, 200, 40, 76, 220, 0, 132,
    140, 181, 25, 25, 255, 148, 0, 82, 82, 156, 99, 99, 99, 49, 49, 49, 44, 22, 170,
    216, 207, 50, 172, 195, 226, 181, 104, 85, 189, 169, 50, 50, 190, 130, 90, 190, 50, 0,
    0, 0, 0, 0,
};
int menu_palette_color_gtmain(int index, int level)
{
    unsigned char *rgb = k_gtmain_ui_color_palette_rgb + index * 3;

    return level * rgb[0] / 255 & 0xff | (level * rgb[1] / 255 & 0xff) << 8 | (level * rgb[2] / 255 & 0xff) << 16;
}
asm("\t.globl\tmenu_palette_color\nmenu_palette_color = menu_palette_color_gtmain\n");
