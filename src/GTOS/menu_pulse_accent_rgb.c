/* Menu alert colour: the alert pulse table's current RGB entry (white or red) scaled by
   scale/255, as 0x00BBGGRR. */
static unsigned char k_gtos_ui_alert_pulse_rgb[16][3] = {
    { 255, 255, 255 }, { 255, 255, 255 }, { 255, 0, 0 }, { 255, 0, 0 },
    { 255, 255, 255 }, { 255, 255, 255 }, { 255, 0, 0 }, { 255, 0, 0 },
    { 255, 255, 255 }, { 255, 255, 255 }, { 255, 0, 0 }, { 255, 0, 0 },
    { 255, 255, 255 }, { 255, 255, 255 }, { 255, 0, 0 }, { 255, 0, 0 },
};
extern signed char g_gtos_ui_pulse_frame;

static int menu_pulse_accent_rgb(int scale)
{
    unsigned char *rgb;

    rgb = k_gtos_ui_alert_pulse_rgb[g_gtos_ui_pulse_frame];
    return scale * rgb[0] / 255 & 0xff | (scale * rgb[1] / 255 & 0xff) << 8 | (scale * rgb[2] / 255 & 0xff) << 16;
}
