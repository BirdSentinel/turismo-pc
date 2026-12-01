/* Menu colours: palette entry index as packed 0xBBGGRR, scaled by level out of 255. */
static unsigned char k_gtos_ui_rgb_palette[80] = {
    209, 79, 0, 45, 45, 45, 209, 209, 0, 255, 255, 255, 255, 0, 0, 40, 76, 220, 166,
    228, 244, 154, 121, 184, 45, 45, 45, 209, 79, 0, 60, 56, 200, 40, 76, 220, 0, 132,
    140, 181, 25, 25, 255, 148, 0, 82, 82, 156, 99, 99, 99, 49, 49, 49, 44, 22, 170,
    216, 207, 50, 172, 195, 226, 181, 104, 85, 189, 169, 50, 50, 190, 130, 90, 190, 50, 0,
    0, 0, 0, 0,
};

int menu_palette_color(int index, int level)
{
    unsigned char *rgb = k_gtos_ui_rgb_palette + index * 3;

    return level * rgb[0] / 255 & 0xff | (level * rgb[1] / 255 & 0xff) << 8 | (level * rgb[2] / 255 & 0xff) << 16;
}
