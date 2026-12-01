typedef struct {
    unsigned int w0;
    unsigned int w1;
} GlyphPair;
typedef struct {
    GlyphPair *glyphs;
    int pad[6];
    short cursor_x;
} FontBase;
extern FontBase g_gtmain_font_state;
extern unsigned int g_gtmain_font_color_cmd;
extern unsigned int g_gtmain_font_cursor_xy;
extern void *g_gtmain_font_ot_ptr;
extern unsigned short g_gtmain_font_active_tpage;
extern short g_gtmain_font_pen_x;
extern short g_gtmain_font_glyph_width;
extern unsigned int *g_gtmain_prim_alloc_ptr;
#if defined(VERSION_US) || defined(VERSION_EU)
extern int g_gtmain_us_font_glyph_spacing;
#endif

int font_draw_char(unsigned char ch)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    register FontBase *fs __asm__("$14") = &g_gtmain_font_state;
    register unsigned int off __asm__("$4");
    register unsigned int xy __asm__("$3");
    GlyphPair *base;
    register int cx __asm__("$12");
    register int w __asm__("$13");
    GlyphPair *gp;

    __asm__ volatile("" : "=r"(fs) : "0"(fs));
    off = (unsigned int)ch << 3;
    __asm__ volatile("" : "=r"(off) : "0"(off));
    xy = g_gtmain_font_cursor_xy;
    base = fs->glyphs;
    cx = g_gtmain_font_pen_x;
    w = *(short *)&g_gtmain_us_font_glyph_spacing;
    __asm__ volatile("" : "=r"(xy), "=r"(base), "=r"(cx), "=r"(w) : "0"(xy), "1"(base), "2"(cx), "3"(w));
    {
        register int x0 __asm__("$6") = (short)xy;
        register int y0 __asm__("$4");
        gp = (GlyphPair *)((char *)base + off);
        y0 = (int)xy >> 16;
        {
            register unsigned int rw0 __asm__("$10") = gp->w0;
            register unsigned int rw1 __asm__("$3") = gp->w1;
            register unsigned int rgh __asm__("$11") = rw0 >> 24;
            if (rgh != 0) {
                register unsigned int gw __asm__("$7");
                register int dx __asm__("$5");
                register int dy __asm__("$3");
                register unsigned int *p __asm__("$2");
                register void *ot __asm__("$9");
                register unsigned int color __asm__("$6");
                register unsigned short tpage __asm__("$8");
                register unsigned int hdr __asm__("$4");
                gw = (rw0 >> 16) & 0xff;
                dx = rw1 & 0xff;
                dx = x0 + dx;
                dx += cx;
                dy = y0 + ((rw1 >> 8) & 0xff) - 4;
                __asm__ volatile("" : "=r"(gw), "=r"(dx), "=r"(dy) : "0"(gw), "1"(dx), "2"(dy));
                p = g_gtmain_prim_alloc_ptr;
                ot = g_gtmain_font_ot_ptr;
                color = g_gtmain_font_color_cmd;
                tpage = g_gtmain_font_active_tpage;
                __asm__ volatile("" : "=r"(p), "=r"(ot), "=r"(color), "=r"(tpage) : "0"(p), "1"(ot), "2"(color), "3"(tpage));
                hdr = 0x04000000;
                ((short *)p)[5] = dy;
                p[0] = hdr;
                p[1] = color;
                ((short *)p)[4] = dx;
                ((short *)p)[8] = gw;
                ((short *)p)[9] = rgh;
                ((short *)p)[6] = rw0;
                ((short *)p)[7] = tpage;
                __asm__ volatile(
                    "lwl %0, 2(%1)\n\t"
                    "swl %2, 2(%1)\n\t"
                    "swl %0, 2(%3)"
                    : "=&r"(hdr) : "r"(ot), "r"((unsigned int)p << 8), "r"(p) : "memory");
                g_gtmain_font_ot_ptr = p;
                g_gtmain_prim_alloc_ptr = p + 5;
            }
        }
    }
    {
        register int ncx __asm__("$2") = cx + w;
        fs->cursor_x = ncx;
    }
    return 0;
#else
    register FontBase *fs __asm__("$15") = &g_gtmain_font_state;
    register unsigned int off __asm__("$4");
    register unsigned int xy __asm__("$3");
    GlyphPair *base;
    register int cx __asm__("$12");
    register int w __asm__("$14");
    GlyphPair *gp;

    __asm__ volatile("" : "=r"(fs) : "0"(fs));
    off = (unsigned int)ch << 3;
    __asm__ volatile("" : "=r"(off) : "0"(off));
    xy = g_gtmain_font_cursor_xy;
    base = fs->glyphs;
    cx = g_gtmain_font_pen_x;
    w = g_gtmain_font_glyph_width;
    __asm__ volatile("" : "=r"(xy), "=r"(base), "=r"(cx), "=r"(w) : "0"(xy), "1"(base), "2"(cx), "3"(w));
    {
        register int x0 __asm__("$5") = (short)xy;
        __asm__ volatile("" : "=r"(x0) : "0"(x0));
        gp = (GlyphPair *)((char *)base + off);
        {
            register unsigned int rw0 __asm__("$9") = gp->w0;
            register unsigned int rw1 __asm__("$10") = gp->w1;
            register unsigned int rgh __asm__("$11") = rw0 >> 24;
            if (rgh != 0) {
                register int y0 __asm__("$13") = (int)xy >> 16;
                register unsigned int gw __asm__("$6");
                register int dx __asm__("$4");
                register unsigned int *p __asm__("$3");
                register void *ot __asm__("$7");
                register unsigned int color __asm__("$5");
                register unsigned short tpage __asm__("$8");
                register unsigned int hdr __asm__("$2");
                __asm__ volatile("" : "=r"(y0) : "0"(y0));
                gw = (rw0 >> 16) & 0xff;
                __asm__ volatile("" : "=r"(gw) : "0"(gw));
                dx = rw1 & 0xff;
                dx = x0 + dx;
                dx += cx;
                __asm__ volatile("" : "=r"(dx) : "0"(dx));
                p = g_gtmain_prim_alloc_ptr;
                ot = g_gtmain_font_ot_ptr;
                color = g_gtmain_font_color_cmd;
                tpage = g_gtmain_font_active_tpage;
                __asm__ volatile("" : "=r"(p), "=r"(ot), "=r"(color), "=r"(tpage) : "0"(p), "1"(ot), "2"(color), "3"(tpage));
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
                ((short *)p)[7] = tpage;
                __asm__ volatile(
                    "lwl %0, 2(%1)\n\t"
                    "swl %2, 2(%1)\n\t"
                    "swl %0, 2(%3)"
                    : "=&r"(dx) : "r"(ot), "r"((unsigned int)p << 8), "r"(p) : "memory");
                g_gtmain_font_ot_ptr = p;
                g_gtmain_prim_alloc_ptr = p + 5;
            }
        }
    }
    {
        register int ncx __asm__("$2") = cx + w;
        fs->cursor_x = ncx;
    }
    return 0;
#endif
}
