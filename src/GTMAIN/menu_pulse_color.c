/* The menus' pulsing grey: pulse_phase's colour in the gray pulse table,
 * scaled by level / 255, as 0xBBGGRR. */
#if defined(VERSION_US) || defined(VERSION_EU)
char k_gtmain_gray_pulse_rgb[64] = {
    255, 255, 255, 245, 245, 245, 238, 238, 238, 220, 220, 220, 212, 212, 212, 204, 204, 204, 196,
    196, 196, 188, 188, 188, 180, 180, 180, 172, 172, 172, 154, 154, 154, 140, 140, 140, 154, 154,
    154, 180, 180, 180, 204, 204, 204, 224, 224, 224, 2, 2, 3, 3, 6, 6, 3, 3, 0,
    4, 0, 4, 6, 6, 6, 6,
};
asm("\t.globl k_gtmain_podium_rank_color_table\nk_gtmain_podium_rank_color_table = k_gtmain_gray_pulse_rgb + 48\n"
    "\t.globl k_gtmain_west_podium_color_table\nk_gtmain_west_podium_color_table = k_gtmain_gray_pulse_rgb + 48\n");
#else
char k_gtmain_gray_pulse_rgb[48] = {
    255, 255, 255, 255, 255, 255, 238, 238, 238, 220, 220, 220, 202, 202, 202, 184, 184, 184, 166,
    166, 166, 148, 148, 148, 130, 130, 130, 112, 112, 112, 94, 94, 94, 70, 70, 70, 116, 116,
    116, 162, 162, 162, 192, 192, 192, 224, 224, 224,
};
#endif
extern char pulse_phase[1];

int menu_pulse_color(int level)
{
    unsigned char *rgb;

    rgb = (unsigned char *)&k_gtmain_gray_pulse_rgb[*pulse_phase * 3];
    return (level * rgb[0] / 0xff & 0xff) | (level * rgb[1] / 0xff & 0xff) << 8 | (level * rgb[2] / 0xff & 0xff) << 16;
}
asm("\t.globl\tmenu_pulse_rgb\nmenu_pulse_rgb = menu_pulse_color\n");
