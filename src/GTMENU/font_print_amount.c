/* Prints an amount with thousands commas at a pen position, aligned on x. */
#include "menu_font.h"

extern MenuFont g_gtmenu_ascii_font_state;
int menu_font_draw_amount_char(char);
int menu_font_amount_width(int, char *);
int insert_commas(char *, char *);
void crt_sprintf_gtos_alias();

void font_print_amount(void *ot, int x, int y, int align, long long amount)
{
    char raw[128];
    char formatted[128];
    unsigned char *p;
    unsigned int c;
    MenuFont *font;

#if defined(VERSION_US) || defined(VERSION_EU)
    crt_sprintf_gtos_alias(raw, "%Ld", amount / 100);
#else
    crt_sprintf_gtos_alias(raw, "%Ld", amount);
#endif
    insert_commas(formatted, raw);
    font = &g_gtmenu_ascii_font_state;
    if (align == 1) {
        x -= menu_font_amount_width(font->id, formatted);
    } else if (align == 2) {
        x -= menu_font_amount_width(font->id, formatted) / 2;
    }
    font->x = x;
    font->y = y;
    font->cursor = 0;
    font->ot = ot;
    p = (unsigned char *)formatted;
    while ((c = *p) != 0) {
        if (c == ',') {
            font->cursor -= 6;
            menu_font_draw_amount_char(',');
        } else {
            menu_font_draw_amount_char((char)c);
        }
        p++;
    }
}
