extern char k_gtmenu_jp_str_day_suffix[];
int game_day_get();
void menu_font_select();
void menu_font_set_color();
int menu_font_measure_text();
int menu_font_draw_text();
void crt_sprintf_gtos_alias();

int draw_game_day(int ot)
{
    int day;
    int text[8];

    menu_font_set_color(0x808080);
    menu_font_select(0);
    day = game_day_get();
    crt_sprintf_gtos_alias((int)&text, (int)"%ld%s", day, (int)k_gtmenu_jp_str_day_suffix);
    return menu_font_draw_text(ot, 0x6e - menu_font_measure_text(0, (int)&text), 0x1a0, (int)&text);
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl\tdraw_game_day_us\ndraw_game_day_us = draw_game_day\n");
#endif
