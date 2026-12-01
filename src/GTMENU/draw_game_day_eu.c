/* The game day label at the foot of a menu page, in the European wording and position. */
#ifdef VERSION_EU
extern char g_gtmenu_eu_loc_day_fmt[];
int game_day_get();
void menu_font_select();
void menu_font_set_color();
int menu_font_draw_text();
void crt_sprintf_gtos_alias();

int draw_game_day_eu(int ot)
{
    int day;
    int text[8];

    menu_font_set_color(0x808080);
    menu_font_select(0);
    day = game_day_get();
    crt_sprintf_gtos_alias((int)&text, (int)g_gtmenu_eu_loc_day_fmt, day);
    return menu_font_draw_text(ot, 0x18, 0x1b0, (int)&text);
}
asm("\t.globl\tdraw_game_day_us\ndraw_game_day_us = draw_game_day_eu\n");
#endif
