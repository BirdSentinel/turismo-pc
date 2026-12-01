/* Draws a string mixing two-byte kanji, drawn from the glyph cache, with
   single-byte characters, drawn as spaced text; only while kanji are enabled. */
extern char kanji_enabled;
extern char g_gtmain_kanji_glyph_cache[];
int draw_spaced_text();
int glyph_cache_draw_kanji();

static void draw_mixed_kanji_string(int ot, int x, int y, unsigned char *str)
{
    int enabled;
    unsigned char ch[2];
    int y_hi;
    unsigned int c;
    int size;

    enabled = kanji_enabled;
    if (enabled == 1) {
        ch[1] = 0;
        c = *str;
        if (c != 0) {
            y_hi = y << 0x10;
            size = 0xc000c;
            do {
                if ((unsigned char)((c ^ 0xa0) - 0x20) < 0x40) {
                    c = (c << 8) | str[1];
                    glyph_cache_draw_kanji(g_gtmain_kanji_glyph_cache,
                                  (unsigned short)c,
                                  ot, (x & 0xffff) | y_hi, size);
                    x += 12;
                    str += 2;
                } else {
                    ch[0] = c;
                    draw_spaced_text(ot, x, y + 2, (int)&ch, 0);
                    x += 8;
                    ++str;
                }
                c = *str;
            } while (c != 0);
        }
    }
}
