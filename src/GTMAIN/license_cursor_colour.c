extern unsigned char g_gtmain_license_ui_phase;

int license_cursor_colour(int code)
{
    unsigned int count = g_gtmain_license_ui_phase;
    unsigned int level = count & 7;
    if (count & 8) {
        level ^= 7;
    }
    level <<= 5;
    return (code << 24) | ((level & 0xff) | ((level & 0xff) << 8));
}
