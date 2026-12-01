/* Draws a label with draw_spaced_text while the kanji cache is enabled. */
extern char kanji_enabled;
int draw_spaced_text();

void draw_west_label_if_enabled(int ot, int x, int y, int text)
{
    if (kanji_enabled == 1) {
        draw_spaced_text(ot, x, y + 2, text, 0);
    }
}
#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl\tdraw_kanji_string\ndraw_kanji_string = draw_west_label_if_enabled\n");
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl\tdraw_kanji_string_west\ndraw_kanji_string_west = draw_west_label_if_enabled\n");
#endif
