/* Loads the two menu font texture pages and selects fonts 0 and 2. */
#include "menu_font.h"

extern char k_gtmenu_font_atlas01_data[];
extern char k_gtmenu_font_atlas23_data[];
extern MenuFont g_gtmenu_kanji_font_state;
extern MenuFont g_gtmenu_ascii_font_state;
void menu_font_select();
void load_packed_tpage_tex();

void load_menu_fonts(int page)
{
    load_packed_tpage_tex(&g_gtmenu_ascii_font_state, page, k_gtmenu_font_atlas01_data);
    menu_font_select(0);
    load_packed_tpage_tex(&g_gtmenu_kanji_font_state, page + 1, k_gtmenu_font_atlas23_data);
    menu_font_select(2);
}
