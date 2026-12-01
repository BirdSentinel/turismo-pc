#if !defined(VERSION_US) && !defined(VERSION_EU)
typedef struct {
    short x;
    short y;
    int pad;
} CarLogoPlacementEntry;
extern CarLogoPlacementEntry g_gtmenu_car_logo_offsets_jp[];
extern int g_gtmenu_car_logo_active_idx;
extern int g_gtmenu_car_logo_brightness;
void draw_menu_icon();
void *emit_tpage_prim();
void *emit_sprt_prim();

void draw_logo(int ot, int spriteX, int spriteY)
{
    int shade;
    int offset;
    int entryValue;
    int xOffset;
    short textX;
    short textY;

    textX = spriteX;
    textY = spriteY;
    offset = g_gtmenu_car_logo_active_idx;
    entryValue = g_gtmenu_car_logo_offsets_jp[offset].x;
    xOffset = g_gtmenu_car_logo_offsets_jp[offset].y;
    shade = 1280;
    shade = g_gtmenu_car_logo_brightness * shade;
    shade = (shade / 100) & 0xff;
    emit_sprt_prim(ot, (unsigned short)textX | (textY << 16), 0x79a8d000, 0x300100, shade | (shade << 8) | (shade << 16) | 0x1000000);
    emit_tpage_prim(ot, 607);
    if (g_gtmenu_car_logo_active_idx >= 0) {
        draw_menu_icon(ot, (short)(textX + xOffset), textY, entryValue);
    }
}
#endif
