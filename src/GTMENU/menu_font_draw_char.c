#include "menu_font.h"

extern MenuFont g_gtmenu_ascii_font_state;
extern unsigned int g_gtmenu_ascii_font_color;
extern unsigned int g_gtmenu_ascii_font_pen_x;
extern void *g_gtmenu_ascii_font_ot_tail;
extern unsigned short g_gtmenu_ascii_font_clut;
extern short g_gtmenu_ascii_font_cursor_x;
extern short g_gtmenu_ascii_font_height;
extern unsigned int *g_gtmenu_pkt_ptr;

int menu_font_draw_char(unsigned char ch)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    register MenuFont *fs __asm__("$14") = &g_gtmenu_ascii_font_state;
#else
    register MenuFont *fs __asm__("$15") = &g_gtmenu_ascii_font_state;
#endif
    register unsigned int off __asm__("$4");
    register unsigned int xy __asm__("$3");
    MenuFontGlyphWords *base;
    register int cx __asm__("$12");
#if defined(VERSION_US) || defined(VERSION_EU)
    register int w __asm__("$13");
#else
    register int w __asm__("$14");
#endif
    MenuFontGlyphWords *gp;

    __asm__ volatile("" : "=r"(fs) : "0"(fs));
    off = (unsigned int)ch << 3;
    __asm__ volatile("" : "=r"(off) : "0"(off));
    xy = g_gtmenu_ascii_font_pen_x;
    base = (MenuFontGlyphWords *)fs->glyphs;
    cx = g_gtmenu_ascii_font_cursor_x;
    w = g_gtmenu_ascii_font_height;
    __asm__ volatile("" : "=r"(xy), "=r"(base), "=r"(cx), "=r"(w) : "0"(xy), "1"(base), "2"(cx), "3"(w));
#if defined(VERSION_US) || defined(VERSION_EU)
    {
        register int x0 __asm__("$6") = (int)(xy << 16);
        register int y0 __asm__("$4");
        gp = (MenuFontGlyphWords *)((char *)base + off);
        y0 = (int)xy >> 16;
        __asm__ volatile("" : "=r"(x0), "=r"(gp), "=r"(y0) : "0"(x0), "1"(gp), "2"(y0));
        {
            register unsigned int rw0 __asm__("$10") = gp->uvSize;
            register unsigned int rw1 __asm__("$3") = gp->offset;
            register unsigned int rgh __asm__("$11") = rw0 >> 24;
            x0 >>= 16;
            if (rgh != 0) {
                register unsigned int gw __asm__("$7") = (rw0 >> 16) & 0xff;
                register int dx __asm__("$5");
                register int dy __asm__("$3");
                register unsigned int *p __asm__("$2");
                register void *ot __asm__("$9");
                register unsigned int color __asm__("$6");
                register unsigned short clut __asm__("$8");
                register unsigned int hdr __asm__("$4");
                __asm__ volatile("" : "=r"(gw) : "0"(gw));
                dx = rw1 & 0xff;
                dx = x0 + dx;
                dx += cx;
                __asm__ volatile("" : "=r"(dx) : "0"(dx));
                dy = y0 + ((rw1 >> 8) & 0xff) - 4;
                __asm__ volatile("" : "=r"(dy) : "0"(dy));
                p = g_gtmenu_pkt_ptr;
                ot = g_gtmenu_ascii_font_ot_tail;
                color = g_gtmenu_ascii_font_color;
                clut = g_gtmenu_ascii_font_clut;
                __asm__ volatile("" : "=r"(p), "=r"(ot), "=r"(color), "=r"(clut) : "0"(p), "1"(ot), "2"(color), "3"(clut));
                hdr = 0x04000000;
                p[0] = hdr;
                ((short *)p)[5] = dy;
                p[1] = color;
                ((short *)p)[4] = dx;
                ((short *)p)[8] = gw;
                ((short *)p)[9] = rgh;
                ((short *)p)[6] = rw0;
                ((short *)p)[7] = clut;
                __asm__ volatile(
                    "lwl %0, 2(%1)\n\t"
                    "swl %2, 2(%1)\n\t"
                    "swl %0, 2(%3)"
                    : "=&r"(hdr) : "r"(ot), "r"((unsigned int)p << 8), "r"(p) : "memory");
                g_gtmenu_ascii_font_ot_tail = p;
                g_gtmenu_pkt_ptr = p + 5;
            }
        }
    }
#else
    {
        register int x0 __asm__("$5") = (short)xy;
        __asm__ volatile("" : "=r"(x0) : "0"(x0));
        gp = (MenuFontGlyphWords *)((char *)base + off);
        {
            register unsigned int rw0 __asm__("$9") = gp->uvSize;
            register unsigned int rw1 __asm__("$10") = gp->offset;
            register unsigned int rgh __asm__("$11") = rw0 >> 24;
            if (rgh != 0) {
                register int y0 __asm__("$13") = (int)xy >> 16;
                register unsigned int gw __asm__("$6");
                register int dx __asm__("$4");
                register unsigned int *p __asm__("$3");
                register void *ot __asm__("$7");
                register unsigned int color __asm__("$5");
                register unsigned short clut __asm__("$8");
                register unsigned int hdr __asm__("$2");
                __asm__ volatile("" : "=r"(y0) : "0"(y0));
                gw = (rw0 >> 16) & 0xff;
                __asm__ volatile("" : "=r"(gw) : "0"(gw));
                dx = rw1 & 0xff;
                dx = x0 + dx;
                dx += cx;
                __asm__ volatile("" : "=r"(dx) : "0"(dx));
                p = g_gtmenu_pkt_ptr;
                ot = g_gtmenu_ascii_font_ot_tail;
                color = g_gtmenu_ascii_font_color;
                clut = g_gtmenu_ascii_font_clut;
                __asm__ volatile("" : "=r"(p), "=r"(ot), "=r"(color), "=r"(clut) : "0"(p), "1"(ot), "2"(color), "3"(clut));
                hdr = 0x04000000;
                p[0] = hdr;
                __asm__ volatile("" : : "r"(p) : "memory");
                hdr = y0 + ((rw1 >> 8) & 0xff);
                ((short *)p)[5] = hdr;
                __asm__ volatile("" : : "r"(p) : "memory");
                p[1] = color;
                ((short *)p)[4] = dx;
                ((short *)p)[8] = gw;
                ((short *)p)[9] = rgh;
                ((short *)p)[6] = rw0;
                ((short *)p)[7] = clut;
                __asm__ volatile(
                    "lwl %0, 2(%1)\n\t"
                    "swl %2, 2(%1)\n\t"
                    "swl %0, 2(%3)"
                    : "=&r"(dx) : "r"(ot), "r"((unsigned int)p << 8), "r"(p) : "memory");
                g_gtmenu_ascii_font_ot_tail = p;
                g_gtmenu_pkt_ptr = p + 5;
            }
        }
    }
#endif
    {
        register int ncx __asm__("$2") = cx + w;
        fs->cursor = ncx;
    }
    return 0;
}
