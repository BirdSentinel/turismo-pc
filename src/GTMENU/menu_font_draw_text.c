#include "menu_font.h"

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern MenuFontGlyph k_gtmenu_font2_glyphs[];
extern MenuFontGlyph k_gtmenu_font3_glyphs[];
extern unsigned short k_gtmenu_jp_sjis_char_table[];
extern MenuFont g_gtmenu_kanji_font_state;
int find_char_code(unsigned short *arr, unsigned short target);
#endif

extern MenuFont g_gtmenu_ascii_font_state;
extern unsigned int *g_gtmenu_pkt_ptr;

void menu_font_draw_text(int ot, int x, int y, char *str_in)
{
    unsigned char *str = (unsigned char *)str_in;
#if defined(VERSION_US) || defined(VERSION_EU)
    MenuFont *f = &g_gtmenu_ascii_font_state;
    unsigned int ch = *str;

    while (ch != 0) {
        MenuFontGlyphWords *gp;
        unsigned int **kern;
        int color;
        unsigned short clut;
        unsigned int w0, w1, gh;
        unsigned int next;

        ch &= 0xff;
        gp = &((MenuFontGlyphWords *)f->glyphs)[ch];
        kern = f->kerning;
        color = f->color;
        clut = f->clut;
        w0 = gp->uvSize;
        w1 = gp->offset;
        gh = w0 >> 24;
        if (gh != 0) {
            unsigned int gw = (w0 >> 16) & 0xff;
            unsigned int *p = g_gtmenu_pkt_ptr;
            int gy;
            register unsigned int ot_next __asm__("$5");
            g_gtmenu_pkt_ptr = p + 5;
            __asm__ volatile("" : : : "memory");
            gy = y + ((w1 >> 8) & 0xff) - 4;
            __asm__ volatile("" : "=r"(gy) : "0"(gy));
            {
                register unsigned int p8 __asm__("$4") = (unsigned int)p << 8;
                __asm__ volatile(
                    "lwl %0, 2(%1)\n\t"
                    "swl %2, 2(%1)\n\t"
                    "swl %0, 2(%3)"
                    : "=&r"(ot_next) : "r"(ot), "r"(p8), "r"(p) : "memory");
            }
            ((unsigned char *)p)[3] = 4;
            p[1] = color;
            ((short *)p)[4] = x;
            ((short *)p)[5] = gy;
            ((short *)p)[8] = gw;
            ((short *)p)[9] = gh;
            ((short *)p)[6] = w0;
            ((short *)p)[7] = clut;
        }
        str++;
        next = *str;
        if (next - 0x80 < 0x18) {
            int x1 = x + 1;
            x = x1 + ((w1 >> 16) & 0xff);
        } else if (ch < 0x80) {
            unsigned int word_idx = next >> 3;
            unsigned int bit_idx = next & 7;
            unsigned int k = (kern[ch][word_idx] >> (bit_idx << 2)) & 0xf;
            int x1 = x + 1;
            x = x1 + (((w1 >> 16) & 0xff) - k);
            if ((ch | 0x20) == 'p' && *(signed char *)str == '.') {
                x += 6;
            }
        } else {
            x++;
            x += (w1 >> 16) & 0xff;
        }
        ch = next;
    }
    font_add_tpage(f, (unsigned int *)ot);
#else
    MenuFont *f = &g_gtmenu_ascii_font_state;
    int is_kanji = 0;
    int page_x = (g_gtmenu_kanji_font_state.tpage & 0xf) << 6;
    unsigned int ch = *str;

    if (ch != 0) {
        int clut_row0 = page_x >> 4;
        int clut_row1 = clut_row0 | 0x40;
        do {
            MenuFontGlyphWords *gp;
            unsigned int **kern;
            int color;
            unsigned short clut;
            unsigned int w0, w1, gh;
            int next;

            if (ch == '_') {
                ch = ' ';
            }
            if (ch - 0x80 < 0x18) {
                if (!is_kanji) {
                    font_add_tpage(f, (unsigned int *)ot);
                    f = &g_gtmenu_kanji_font_state;
                    is_kanji = 1;
                }
                str++;
            }
            if (ch == 0x83) {
                f->clut = clut_row1;
                f->glyphs = k_gtmenu_font3_glyphs;
                ch = (*str | 0x8300) - 0x833f;
                if (ch >= 0x40) {
                    ch--;
                }
            } else if (ch - 0x80 < 0x18) {
                f->clut = clut_row0;
                f->glyphs = k_gtmenu_font2_glyphs;
                { unsigned int lo = *str; ch = find_char_code(k_gtmenu_jp_sjis_char_table, ((ch << 8) & 0xff00) | lo); }
            } else if (is_kanji) {
                font_add_tpage(f, (unsigned int *)ot);
                f = &g_gtmenu_ascii_font_state;
                is_kanji = 0;
            }

            gp = &((MenuFontGlyphWords *)f->glyphs)[ch];
            kern = f->kerning;
            color = f->color;
            clut = f->clut;
            w0 = gp->uvSize;
            w1 = gp->offset;
            gh = w0 >> 24;
            if (gh != 0) {
                unsigned int gw = (w0 >> 16) & 0xff;
                int gy = y + ((w1 >> 8) & 0xff);
                unsigned int *p = g_gtmenu_pkt_ptr;
                register unsigned int ot_next __asm__("$4");
                g_gtmenu_pkt_ptr = p + 5;
                __asm__ volatile(
                    "lwl %0, 2(%1)\n\t"
                    "swl %2, 2(%4)\n\t"
                    "swl %0, 2(%3)"
                    : "=&r"(ot_next) : "r"(ot), "r"((unsigned int)p << 8), "r"(p), "r"(ot) : "memory");
                ((unsigned char *)p)[3] = 4;
                p[1] = color;
                ((short *)p)[4] = x;
                ((short *)p)[5] = gy;
                ((short *)p)[8] = gw;
                ((short *)p)[9] = gh;
                ((short *)p)[6] = w0;
                ((short *)p)[7] = clut;
            }
            str++;
            next = *str;
            if ((unsigned int)(next - 0x80) < 0x18) {
                x++;
                x += (w1 >> 16) & 0xff;
            } else if (ch < 0x80) {
                int word_idx = next >> 3;
                int bit_idx;
                int k;
                x++;
                bit_idx = next & 7;
                k = (kern[ch][word_idx] >> (bit_idx << 2)) & 0xf;
                x += ((w1 >> 16) & 0xff) - k;
                if ((ch | 0x20) == 'p' && *(signed char *)str == '.') {
                    x += 6;
                }
            } else {
                x++;
                x += (w1 >> 16) & 0xff;
            }
            ch = next;
        } while (ch != 0);
    }
    font_add_tpage(f, (unsigned int *)ot);
#endif
}
