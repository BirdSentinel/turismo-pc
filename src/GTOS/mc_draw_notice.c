int kanji_string_width(int);
void draw_kanji_string(void *, int, int, unsigned char *);

void mc_draw_notice(void *ot, int x, int y, unsigned char *text)
{
    int offset;

    offset = (kanji_string_width((int)text) >> 1) - 160;
    draw_kanji_string(ot, x - offset, y + 114, text);
}

void mc_draw_two_line_notice(void *ot, int x, int y, unsigned char *first, unsigned char *second)
{
    int firstOffset;
    int secondOffset;

    firstOffset = (kanji_string_width((int)first) >> 1) - 160;
    draw_kanji_string(ot, x - firstOffset, y + 114, first);
    secondOffset = (kanji_string_width((int)second) >> 1) - 160;
    draw_kanji_string(ot, x - secondOffset, y + 130, second);
}
