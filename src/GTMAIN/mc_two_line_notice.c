extern void draw_kanji_string();
extern int kanji_string_width();
#if defined(VERSION_US) || defined(VERSION_EU)
extern void mc_set_text_style_west(int);
#endif

void mc_draw_two_line_notice(void *ot, int x, int y, unsigned char *first, unsigned char *second
#if defined(VERSION_US) || defined(VERSION_EU)
                   , int color
#endif
)
{
    int firstOffset;
    int secondOffset;

#if defined(VERSION_US) || defined(VERSION_EU)
    mc_set_text_style_west(color);
#endif
    firstOffset = (kanji_string_width((int)first) >> 1) - 160;
    draw_kanji_string(ot, x - firstOffset, y + 114, first);
    secondOffset = (kanji_string_width((int)second) >> 1) - 160;
    draw_kanji_string(ot, x - secondOffset, y + 130, second);
}
#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl\tmc_dialog_draw_two_lines_us\nmc_dialog_draw_two_lines_us = mc_draw_two_line_notice\n");
#endif
