#ifdef VERSION_EU
extern void draw_kanji_string_west();
extern int kanji_string_width_west();
#if defined(VERSION_US) || defined(VERSION_EU)
extern void mc_dialog_set_font(int);
#endif
void mc_dialog_draw_two_lines_eu(void *ot, int x, int y, unsigned char *first, unsigned char *second
#if defined(VERSION_US) || defined(VERSION_EU)
                   , int color
#endif
)
{
    int firstOffset;
    int secondOffset;

#if defined(VERSION_US) || defined(VERSION_EU)
    mc_dialog_set_font(color);
#endif
    firstOffset = (kanji_string_width_west((int)first) >> 1) - 160;
    draw_kanji_string_west(ot, x - firstOffset, y + 114, first);
    secondOffset = (kanji_string_width_west((int)second) >> 1) - 160;
    draw_kanji_string_west(ot, x - secondOffset, y + 130, second);
}

asm("\t.globl\tmc_dialog_draw_two_lines_us\nmc_dialog_draw_two_lines_us = mc_dialog_draw_two_lines_eu\n");
#endif
