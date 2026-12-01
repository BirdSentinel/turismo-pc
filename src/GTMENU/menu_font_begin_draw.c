/* Starts a run of ASCII menu-font text: emits its texture page into the
   ordering table and sets the pen position. */
extern int g_gtmenu_ascii_font_pen_x;
extern int g_gtmenu_ascii_font_pen_y;
extern void *g_gtmenu_ascii_font_ot_tail;
unsigned int *menu_font_emit_tpage(unsigned int *ot);

static unsigned int *menu_font_begin_draw(unsigned int *ot, int x, int y)
{
    unsigned int *tail;

    tail = menu_font_emit_tpage(ot);
    g_gtmenu_ascii_font_ot_tail = tail;
    *(short *)&g_gtmenu_ascii_font_pen_x = x;
    *(short *)&g_gtmenu_ascii_font_pen_y = y;
    return tail;
}
