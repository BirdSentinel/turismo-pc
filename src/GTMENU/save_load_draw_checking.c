extern const char card_checking_msg[];
extern const char please_wait_msg[];
int save_load_darken_choices();
int draw_kanji_text();

int save_load_draw_checking(int ot)
{
    draw_kanji_text(ot, 0xc8, 0x154, 0x707070, 0, (int)card_checking_msg);
    draw_kanji_text(ot, 0xf0, 0x168, 0x707070, 0, (int)please_wait_msg);
    return save_load_darken_choices(ot);
}
