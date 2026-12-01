/* Menu alert pulse: scales the current white/red pulse step by a brightness into a packed 0xBBGGRR colour. */
#ifdef VERSION_EU
unsigned char k_gtmain_alert_pulse_rgb[16][3] = {
    { 255, 255, 255 }, { 255, 255, 255 }, { 255, 0, 0 }, { 255, 0, 0 },
    { 255, 255, 255 }, { 255, 255, 255 }, { 255, 0, 0 }, { 255, 0, 0 },
    { 255, 255, 255 }, { 255, 255, 255 }, { 255, 0, 0 }, { 255, 0, 0 },
    { 255, 255, 255 }, { 255, 255, 255 }, { 255, 0, 0 }, { 255, 0, 0 },
};
extern char pulse_phase[1];

int menu_flash_color(int scale)
{
    unsigned char *rgb;

    rgb = k_gtmain_alert_pulse_rgb[*pulse_phase];
    return (scale * rgb[0] / 255 & 0xff) | (scale * rgb[1] / 255 & 0xff) << 8 | (scale * rgb[2] / 255 & 0xff) << 16;
}
#endif
