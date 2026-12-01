#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_gtmain_jp_license_title_buf[];
#endif
int font_set_face();
int font_set_tint();
int font_print_string();

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_license_title_buf[];
#endif

void draw_license_title(int ot)
{
    font_set_face(3);
    font_set_tint(0x808080);
#if defined(VERSION_US) || defined(VERSION_EU)
    font_print_string(ot, 0x10, 0x11, (int)g_gtmain_license_title_buf);
#else
    font_print_string(ot, 0x10, 0x10, (int)g_gtmain_jp_license_title_buf);
#endif
}
