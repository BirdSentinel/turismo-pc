extern int g_gtmain_eu_font_load_countdown;

int loading_banner_done(void)
{
    return (unsigned char)(g_gtmain_eu_font_load_countdown == 0);
}
