extern void draw_kanji_string_gtmain();
int kanji_string_width_gtmain(int);
#if defined(VERSION_US) || defined(VERSION_EU)
void mc_set_text_style_west(int);
int west_label_width(int);
void draw_west_label_if_enabled(int, int, int, int);
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
void mc_draw_centered_notice(void *ot, int x, int y, unsigned char *text, int text_style)
{
    int offset;

    mc_set_text_style_west(text_style);
    offset = (west_label_width((int)text) >> 1) - 160;
    draw_west_label_if_enabled((int)ot, x - offset, y + 114, (int)text);
}
#else
void mc_draw_centered_notice(void *ot, int x, int y, unsigned char *text)
{
    int offset;

    offset = (kanji_string_width_gtmain((int)text) >> 1) - 160;
    draw_kanji_string_gtmain(ot, x - offset, y + 114, text);
}
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl\tmc_dialog_draw_line\nmc_dialog_draw_line = mc_draw_centered_notice\n");
#endif
#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl\tmc_draw_notice\nmc_draw_notice = mc_draw_centered_notice\n");
#endif
