#ifdef VERSION_US
extern int k_gtmenu_us_logo_icon_col;
extern int k_gtmenu_us_logo_xoff_col;
extern int k_gtmenu_us_alt_logo_icon_col;
extern int k_gtmenu_us_alt_logo_xoff_col;
extern int g_gtmenu_us_logo_index;
extern int g_gtmenu_us_logo_shade_scale;
extern int g_gtmenu_us_logo_alt_flag;
int draw_menu_icon();
int emit_tpage_prim();
void emit_sprt_prim();

void draw_logo(int ot, int spriteX, int spriteY)
{
    unsigned int packedXY;
    int offset;
    int entryValue;
    int xOffset;
    int otherOffset;
    int scale;
    int packedUV;
    int packedSize;
    int mode;
    int shade;
    short textX;
    short textY;

    packedXY = (unsigned short)spriteX | (unsigned int)(unsigned short)spriteY << 16;
    packedSize = 0x300100;
    packedUV = 0x79a8d000;
    mode = g_gtmenu_us_logo_alt_flag;
    scale = 0x500;
    textX = spriteX;
    textY = spriteY;
    if (mode != 0) {
        offset = g_gtmenu_us_logo_index << 3;
        entryValue = *(short *)((int)&k_gtmenu_us_alt_logo_icon_col + offset);
        xOffset = *(short *)((int)&k_gtmenu_us_alt_logo_xoff_col + offset);
    } else {
        otherOffset = g_gtmenu_us_logo_index << 3;
        entryValue = *(short *)((int)&k_gtmenu_us_logo_icon_col + otherOffset);
        xOffset = *(short *)((int)&k_gtmenu_us_logo_xoff_col + otherOffset);
    }
    shade = scale * g_gtmenu_us_logo_shade_scale / 0x64 & 0xff;
    emit_sprt_prim(ot, packedXY, packedUV, packedSize, shade | shade << 8 | shade << 0x10 | 0x1000000);
    emit_tpage_prim(ot, 0x25f);
    if (g_gtmenu_us_logo_index >= 0) {
        draw_menu_icon(ot, (short)(textX + xOffset), (short)textY, entryValue);
    }
}
#endif
