/* Proportional bitmap text: glyph sprites linked into an ordering table entry,
   advanced by each glyph's width, its kerning against the next and a spacing. */
typedef struct {
    unsigned int uvSize;
    unsigned int metrics;
} FontGlyph;

typedef struct {
    FontGlyph *glyphs;
    unsigned int **kern;
    unsigned short clut;
    unsigned short drawMode;
    unsigned int color;
    int origin_xy;
    int ot_link;
    unsigned short tpage;
} FontState;

typedef struct {
    unsigned int tag;
    unsigned int color;
    short x, y;
    unsigned short uv, tpage;
    unsigned short w, h;
} GlyphPacket;

extern char g_gtos_font_state[];
extern unsigned int *g_gtos_gpu_pkt_ptr;
void *add_tpage(unsigned short *, void *);

static void font_draw_string_spaced(FontState *font, void *ot, int x, int y, char *text, int spacing)
{
    void *head;
    GlyphPacket *packet;
    FontGlyph *glyphs;
    unsigned int **kern;
    unsigned int color;
    int code;
    unsigned short tpage;

#if defined(VERSION_US) || defined(VERSION_EU)
    y -= 4;
#endif
    head = add_tpage((unsigned short *)font, ot);
    packet = (GlyphPacket *)g_gtos_gpu_pkt_ptr;
    glyphs = font->glyphs;
    kern = font->kern;
    color = font->color;
    code = *text;
    tpage = font->tpage;
    while (code != 0) {
        unsigned int uvSize, metrics, height;
        int next, idx, shift, adj;
#if defined(VERSION_US) || defined(VERSION_EU)
        code &= 0xff;
#endif
        uvSize = glyphs[code].uvSize;
        metrics = glyphs[code].metrics;
        height = uvSize >> 24;
        if (height != 0) {
            unsigned int link;
            unsigned int sh;
            packet->tag = 0x04000000;
            packet->y = y + ((metrics >> 8) & 0xff);
            packet->w = (uvSize >> 16) & 0xff;
            packet->color = color;
            packet->x = x;
            packet->h = height;
            packet->uv = uvSize;
            packet->tpage = tpage;
            sh = (unsigned int)packet << 8;
            __asm__ volatile("lwl %0, 0(%1)" : "=r"(link) : "r"((char *)head + 2));
            __asm__ volatile("swl %0, 2(%1)" : : "r"(sh), "r"(head) : "memory");
            __asm__ volatile("swl %0, 0(%1)" : : "r"(link), "r"((char *)packet + 2) : "memory");
            packet++;
        }
#if defined(VERSION_US) || defined(VERSION_EU)
        text++;
        next = *text;
        idx = ((unsigned char)next) >> 3;
        shift = (next & 7) << 2;
        adj = (kern[code][idx] >> shift) & 0xf;
#else
        next = *(signed char *)++text;
        idx = next >> 3;
        shift = (next & 7) << 2;
        adj = (kern[code][idx] >> shift) & 0xf;
#endif
        x += ((metrics >> 16) & 0xff) - adj + spacing;
        code = next;
    }
    g_gtos_gpu_pkt_ptr = (unsigned int *)packet;
}

int draw_text_kerned(int ot, int x, int y, int text, int spacing)
{
    font_draw_string_spaced((FontState *)g_gtos_font_state, (void *)ot, x, y, (char *)text, spacing);
}
