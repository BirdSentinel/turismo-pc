#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmenu_us_loc_mc_checking_str[];
void draw_text_in_box();
#else
const char k_gtmenu_trade_mc_checking_jp[36] = {
    165, 225, 165, 226, 165, 234, 161, 188, 165, 171, 161, 188, 165, 201, 164, 242, 165, 193, 165,
    167, 165, 195, 165, 175, 195, 230, 164, 199, 164, 185, 161, 163, 0, 0, 0, 0,
};
const char k_gtmenu_trade_please_wait_jp[24] = {
    164, 183, 164, 208, 164, 233, 164, 175, 164, 170, 194, 212, 164, 193, 178, 188, 164, 181, 164,
    164, 161, 163, 0, 0,
};
int draw_kanji_text();
#endif
void trade_draw_options(int ot);

void trade_draw_card_check(int ot)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    short rect[4];

    rect[0] = 0;
#ifdef VERSION_EU
    rect[1] = 366;
    rect[2] = 640;
    rect[3] = 382;
#else
    rect[1] = 350;
    rect[2] = 640;
    rect[3] = 366;
#endif
    draw_text_in_box(ot, rect, 0x707070, g_gtmenu_us_loc_mc_checking_str);
#else
    draw_kanji_text(ot, 0xc8, 0x154, 0x707070, 0, (int)k_gtmenu_trade_mc_checking_jp);
    draw_kanji_text(ot, 0xf0, 0x168, 0x707070, 0, (int)k_gtmenu_trade_please_wait_jp);
#endif
    trade_draw_options(ot);
}
