/* Tune part list: one tire row's compounds, "Normal" or front and rear "Soft"/"Hard" (flags 4, 2, 1). */
extern char k_gtmain_tire_str_normal[];
extern char k_gtmain_tire_fmt_front[];
extern char k_gtmain_tire_fmt_rear[];
extern char k_gtmain_tire_str_soft[];
extern char k_gtmain_tire_str_hard[];
int font_string_width();
int font_print_string();
void crt_sprintf_gtos_alias();

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_loc_string_block[];
#endif

void tire_compound_draw(int ot, int x, int y, int flags)
{
    char buf[16];
    char *s;
#if defined(VERSION_US) || defined(VERSION_EU)

    if (flags & 4) {
        s = g_gtmain_loc_string_block + 0xfd5;
        font_print_string(ot, x - font_string_width(2, s), y, s);
        return;
    }
    s = g_gtmain_loc_string_block + 0x10a0;
    if (!(flags & 1)) {
        s = g_gtmain_loc_string_block + 0x10af;
    }
    crt_sprintf_gtos_alias(buf, g_gtmain_loc_string_block + 0xfe3, s);
    font_print_string(ot, x - 24, y, buf);
    s = g_gtmain_loc_string_block + 0x10a0;
    if (!(flags & 2)) {
        s = g_gtmain_loc_string_block + 0x10af;
    }
    crt_sprintf_gtos_alias(buf, g_gtmain_loc_string_block + 0xfdd, s);
    font_print_string(ot, x - 120, y, buf);
#else
    char *soft;

    if (flags & 4) {
        s = k_gtmain_tire_str_normal;
        font_print_string(ot, x - font_string_width(2, s), y, s);
        return;
    }
    soft = k_gtmain_tire_str_soft;
    s = soft;
    if (!(flags & 1)) {
        s = k_gtmain_tire_str_hard;
    }
    crt_sprintf_gtos_alias(buf, k_gtmain_tire_fmt_rear, s);
    font_print_string(ot, x - 48, y, buf);
    s = soft;
    if (!(flags & 2)) {
        s = k_gtmain_tire_str_hard;
    }
    crt_sprintf_gtos_alias(buf, k_gtmain_tire_fmt_front, s);
    font_print_string(ot, x - 112, y, buf);
#endif
}
