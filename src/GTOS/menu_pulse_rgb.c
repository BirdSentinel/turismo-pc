/* Menu cursor colour: the pulse table's current RGB entry scaled by scale/255, as 0x00BBGGRR. */
extern unsigned char k_gtos_ui_cursor_pulse_rgb[21][3];
extern signed char g_gtos_ui_pulse_frame;

int menu_pulse_rgb(int scale)
{
    unsigned char *rgb;

    rgb = k_gtos_ui_cursor_pulse_rgb[g_gtos_ui_pulse_frame];
    return scale * rgb[0] / 255 & 0xff | (scale * rgb[1] / 255 & 0xff) << 8 | (scale * rgb[2] / 255 & 0xff) << 16;
}
