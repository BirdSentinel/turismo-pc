#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_gtmain_jp_license_exam_title[];
#endif
int font_set_face();
int font_set_tint();
int font_print_string();

#if defined(VERSION_US)
int font_string_width();
extern char g_gtmain_us_str_license_test[];
#elif defined(VERSION_EU)
int font_string_width();
extern char g_gtmain_eu_str_license_test[];
#endif

void draw_license_examination(int ot)
{
#if defined(VERSION_US)
    int width;

    width = font_string_width(1, g_gtmain_us_str_license_test);
    font_set_face(1);
    font_set_tint(0x808080);
    font_print_string(ot, 304 - width, 0x20, (int)g_gtmain_us_str_license_test);
#elif defined(VERSION_EU)
    int width;

    width = font_string_width(1, g_gtmain_eu_str_license_test);
    font_set_face(1);
    font_set_tint(0x808080);
    font_print_string(ot, 304 - width, 0x20, (int)g_gtmain_eu_str_license_test);
#else
    font_set_face(1);
    font_set_tint(0x808080);
    font_print_string(ot, 0xa0, 0x20, (int)g_gtmain_jp_license_exam_title);
#endif
}
