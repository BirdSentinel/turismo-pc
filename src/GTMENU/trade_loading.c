static short g_gtmenu_trade_loading_scroll = 0;
static unsigned short g_gtmenu_trade_loading_phase = 0;
void menu_font_select(int);
void menu_font_set_color(int);
void menu_font_draw_text();
void *emit_draw_area_prim();

void trade_draw_loading(int ot)
{
    int scroll;
    int phase;
    int pulse;
    int col;
    int i;
    int x;
    int y;

    scroll = g_gtmenu_trade_loading_scroll + 1;
    if (scroll >= 160) {
        scroll -= 160;
    }
    g_gtmenu_trade_loading_scroll = scroll;
    phase = g_gtmenu_trade_loading_phase + 8;
    g_gtmenu_trade_loading_phase = phase;
    pulse = (255 - (phase & 0x1ff)) >> 1;
    if (pulse < 0) {
        pulse = -pulse;
    }
    emit_draw_area_prim(ot, 0, 0, 0x77e7f);
    menu_font_select(1);
    col = pulse & 0xff;
    menu_font_set_color(col | (col << 8) | 0x800000);
    i = 0;
    x = 72 - scroll;
    y = 272;
    do {
        menu_font_draw_text(ot, x, y, "LOADING");
        i++;
        x += 160;
    } while (i < 3);
    emit_draw_area_prim(ot, 0, 0x36048, 0x5415d);
}
