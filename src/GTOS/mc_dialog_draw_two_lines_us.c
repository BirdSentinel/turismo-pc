#ifdef VERSION_US
#if defined(VERSION_US) || defined(VERSION_EU)
extern void mc_dialog_set_font(int fade);
extern int kanji_string_width_west(int text);
extern void draw_kanji_string_west(int ot, int x, int y, int text);

void mc_dialog_draw_two_lines_us(int ot, int x, int y, int first, int second, int fade)
{
    int firstOffset;
    int secondOffset;

    mc_dialog_set_font(fade);
    firstOffset = (kanji_string_width_west(first) >> 1) - 160;
    draw_kanji_string_west(ot, x - firstOffset, y + 114, first);
    secondOffset = (kanji_string_width_west(second) >> 1) - 160;
    draw_kanji_string_west(ot, x - secondOffset, y + 130, second);
}
#endif
#endif
