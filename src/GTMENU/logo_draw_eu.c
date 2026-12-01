#ifdef VERSION_EU
extern int k_gtmenu_eu_logo_icon_col;
extern int k_gtmenu_eu_logo_xoff_col;
extern int k_gtmenu_eu_alt_logo_icon_col;
extern int k_gtmenu_eu_alt_logo_xoff_col;
extern int g_gtmenu_eu_logo_shade_scale;
int draw_menu_icon();
int emit_tpage_prim();
void emit_sprt_prim();

extern int g_gtmenu_eu_logo_idx_us_confirm;
extern int g_gtmenu_eu_logo_alt_flag;

void draw_logo(int ot, int x, int y)
{
    int xy;
    int offset;
    int icon;
    int iconX;
    int wh, uv, shade;
    int alternate;
    short textX, textY;

    xy = x & 0xffff | y << 0x10;
    wh = 0x300100;
    uv = 0x79a8d000;
    alternate = g_gtmenu_eu_logo_alt_flag;
    shade = 0x500;
    textX = x;
    textY = y;
    if (alternate != 0) {
        offset = g_gtmenu_eu_logo_idx_us_confirm << 3;
        icon = *(short *)((int)&k_gtmenu_eu_alt_logo_icon_col + offset);
        iconX = *(short *)((int)&k_gtmenu_eu_alt_logo_xoff_col + offset);
    } else {
        offset = g_gtmenu_eu_logo_idx_us_confirm << 3;
        icon = *(short *)((int)&k_gtmenu_eu_logo_icon_col + offset);
        iconX = *(short *)((int)&k_gtmenu_eu_logo_xoff_col + offset);
    }
    shade = shade * g_gtmenu_eu_logo_shade_scale / 0x64 & 0xff;
    emit_sprt_prim(ot, xy, uv, wh, shade | shade << 8 | shade << 0x10 | 0x1000000);
    emit_tpage_prim(ot, 0x25f);
    if (g_gtmenu_eu_logo_idx_us_confirm >= 0) {
        draw_menu_icon(ot, (short)(textX + iconX), (short)textY, icon);
    }
}
#endif
