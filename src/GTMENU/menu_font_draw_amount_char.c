#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "menu_font.h"

extern MenuFont g_gtmenu_ascii_font_state;
extern int g_gtmenu_ascii_font_pen_x;
extern short g_gtmenu_ascii_font_id, g_gtmenu_ascii_font_cursor_x;
extern unsigned int *g_gtmenu_pkt_ptr;

int menu_font_draw_amount_char(char ch)
{
    MenuFont *font = &g_gtmenu_ascii_font_state;
    int origin = g_gtmenu_ascii_font_pen_x;
    int y = origin >> 16;
    int x = (short)origin;
    int mode = g_gtmenu_ascii_font_id;
    int cursor = g_gtmenu_ascii_font_cursor_x;
    int c = ch & 0xff;
    int advance;
    MenuFontGlyphWords *glyph;
    unsigned int uvSize, offset;
    int height;

    if (mode == 0) {
        if (ch == ',')
            advance = 10;
        else
            advance = font->height - 2;
    } else {
        if (ch == ',')
            advance = 10;
        else
            advance = font->height - 2;
    }
    glyph = (MenuFontGlyphWords *)font->glyphs;
    glyph += c;
    uvSize = glyph->uvSize;
    offset = glyph->offset;
    height = uvSize >> 24;
    if (height != 0) {
        int width = (uvSize >> 16) & 255;
        int px = x + (offset & 255) + cursor;
#if defined(VERSION_US) || defined(VERSION_EU)
        int py = y + ((offset >> 8) & 255) - 4;
#endif
        SPRT *p = (SPRT *)g_gtmenu_pkt_ptr;
        void *tail = font->ot;
        unsigned int color = font->color;
        unsigned short clut = font->clut;

        p->tag = 4 << 24;
        *(unsigned int *)&p->r0 = color;
#if defined(VERSION_US) || defined(VERSION_EU)
        p->x0 = px;
        p->y0 = py;
#else
        p->y0 = y + ((offset >> 8) & 255);
        p->x0 = px;
#endif
        p->w = width;
        p->h = height;
        *(unsigned short *)&p->u0 = uvSize;
        p->clut = clut;
        {
            unsigned int ot_next;
            unsigned int _sh = (unsigned int)p << 8;
            __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(tail));
            __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(tail) : "memory");
            __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(p) : "memory");
        }
        font->ot = p;
        g_gtmenu_pkt_ptr = (unsigned int *)(p + 1);
    }
    font->cursor = cursor + advance;
    return 0;
}
