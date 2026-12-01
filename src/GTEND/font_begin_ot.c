/* Starts the font's text in an ordering table: emits the font's texture page
   there, and the glyphs drawn next are linked after it. */

extern char g_gtend_font[];
extern void *g_gtend_font_ot;
void *font_emit_tpage();

void font_begin_ot(void *ot)
{
    g_gtend_font_ot = font_emit_tpage(g_gtend_font, ot);
}
