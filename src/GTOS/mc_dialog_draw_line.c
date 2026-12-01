#if defined(VERSION_US) || defined(VERSION_EU)
extern void mc_dialog_set_font(int fade);
extern int kanji_string_width_west(int text);
extern void draw_kanji_string_west(int ot, int x, int y, int text);

void mc_dialog_draw_line(int ot, int x, int y, int text, int fade)
{
    int offset;

    mc_dialog_set_font(fade);
    offset = (kanji_string_width_west(text) >> 1) - 160;
    draw_kanji_string_west(ot, x - offset, y + 114, text);
}
#endif
