typedef struct {
    unsigned int w0;
    unsigned int w1;
} GlyphPair;
typedef struct {
    GlyphPair *glyphs;
    unsigned int **kerns;
    unsigned short base_clut;
    short base_tpage;
    unsigned int color;
    int origin_xy;
    int ot_link;
    unsigned short tpage;
} FontState;
extern unsigned int *g_gtmain_prim_alloc_ptr;
void *font_emit_tpage(FontState *, void *);

void font_render_string(FontState *fs, void *ot, int x, int y, char *s)
{
    void *cur_ot;
    register unsigned int *p __asm__("$5");
    register GlyphPair *glyphs __asm__("$12");
    register unsigned int **kerns __asm__("$11");
    register unsigned int color __asm__("$10");
    register unsigned short tpage __asm__("$9");
#if defined(VERSION_US) || defined(VERSION_EU)
    int c;
#else
    register int c __asm__("$6");
#endif

    cur_ot = font_emit_tpage(fs, ot);
    p = g_gtmain_prim_alloc_ptr;
    __asm__("" : "=r"(y) : "0"(y));
    glyphs = fs->glyphs;
    kerns = fs->kerns;
    color = fs->color;
    c = *s;
    tpage = fs->tpage;
    if (c != 0) {
        register unsigned int hdr __asm__("$13") = 0x04000000;
        __asm__("" : "=r"(hdr) : "0"(hdr));
        do {
#if defined(VERSION_US) || defined(VERSION_EU)
            c &= 0xff;
#endif
            {
                unsigned int w0 = glyphs[c].w0;
                register unsigned int w1 __asm__("$7") = glyphs[c].w1;
                unsigned int gh = w0 >> 24;
                if (gh != 0) {
                    register unsigned int ot_next __asm__("$3");
#if defined(VERSION_US) || defined(VERSION_EU)
                    ((short *)p)[5] = y + ((w1 >> 8) & 0xff) - 4;
#else
                    ((short *)p)[5] = y + ((w1 >> 8) & 0xff);
#endif
                    ((short *)p)[8] = (w0 >> 16) & 0xff;
                    p[0] = hdr;
                    p[1] = color;
                    ((short *)p)[4] = x;
                    ((short *)p)[9] = gh;
                    ((short *)p)[6] = w0;
                    ((short *)p)[7] = tpage;
                    __asm__ volatile(
                        "lwl %0, 2(%1)\n\t"
                        "swl %2, 2(%1)\n\t"
                        "swl %0, 2(%3)"
                        : "=&r"(ot_next) : "r"(cur_ot), "r"((unsigned int)p << 8), "r"(p) : "memory");
                    p += 5;
                }
                {
                    __asm__("" : "=r"(s) : "0"(s));
                    __asm__("" : "=r"(s) : "0"(s));
                    __asm__("" : "=r"(s) : "0"(s));
                    s++;
                    {
#if defined(VERSION_US) || defined(VERSION_EU)
                        register unsigned int off __asm__("$4") = c << 2;
                        register unsigned int *row __asm__("$4");
                        register int next __asm__("$3");
                        register unsigned int idx __asm__("$2");
                        register int shift __asm__("$3");
                        register unsigned int val __asm__("$4");
                        register unsigned int adv __asm__("$2");
                        register int kern __asm__("$4");
                        register int x1 __asm__("$3");
                        __asm__("" : "=r"(off) : "0"(off));
                        next = *s;
                        row = *(unsigned int **)((unsigned int)off + (unsigned int)kerns);
                        c = next;
                        idx = (unsigned int)next >> 1;
                        __asm__ volatile("" : "=r"(idx) : "0"(idx));
                        shift = next & 7;
                        {
                            register unsigned int ep __asm__("$2") = (idx & 0x7c) + (unsigned int)row;
                            __asm__ volatile("" : "=r"(ep) : "0"(ep));
                            shift <<= 2;
                            val = *(unsigned int *)ep;
                        }
                        __asm__ volatile("" : "=r"(w1) : "0"(w1));
                        adv = (w1 >> 16) & 0xff;
                        val >>= shift;
                        kern = val & 0xf;
                        x1 = x + 1;
                        __asm__ volatile("" : "=r"(x1) : "0"(x1));
                        x = x1 + (adv - kern);
#else
                        register unsigned int off __asm__("$3") = c << 2;
                        register unsigned int *row __asm__("$3");
                        register int next __asm__("$4");
                        register int idx __asm__("$2");
                        register int shift __asm__("$4");
                        register unsigned int val __asm__("$3");
                        register unsigned int adv __asm__("$2");
                        register int kern __asm__("$3");
                        register int x1 __asm__("$4");
                        __asm__("" : "=r"(off) : "0"(off));
                        next = *(signed char *)s;
                        row = *(unsigned int **)((unsigned int)off + (unsigned int)kerns);
                        c = next;
                        idx = next >> 3;
                        __asm__ volatile("" : "=r"(idx) : "0"(idx));
                        shift = next & 7;
                        {
                            register unsigned int ep __asm__("$2") = ((unsigned int)idx << 2) + (unsigned int)row;
                            __asm__ volatile("" : "=r"(ep) : "0"(ep));
                            shift <<= 2;
                            val = *(unsigned int *)ep;
                        }
                        __asm__ volatile("" : "=r"(w1) : "0"(w1));
                        adv = (w1 >> 16) & 0xff;
                        kern = (val >> shift) & 0xf;
                        x1 = x + 1;
                        __asm__ volatile("" : "=r"(x1) : "0"(x1));
                        x = x1 + (adv - kern);
#endif
                    }
                }
            }
        } while (c != 0);
    }
    g_gtmain_prim_alloc_ptr = p;
}
