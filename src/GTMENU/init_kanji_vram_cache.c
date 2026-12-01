typedef struct {
    short x, y, w, h;
} __attribute__((aligned(4))) Rect80023E78;

typedef struct {
    void *end;
    void *cur;
    int before_start_padding;
    void *start;
    int vram_origin_reserved;
    int vram_extent_reserved;
    unsigned short clut;
    unsigned short pad1A;
    unsigned char pad1C[20];
    unsigned char data[8192];
} KanjiVramCacheBuf;

extern unsigned char g_gtmenu_glyph_vram_clear_buf[];
extern KanjiVramCacheBuf g_gtmenu_glyph_cache_state;
extern unsigned char k_gtmenu_grayscale_clut16[];
void crt_memset(void *, int, int);
void glyph_cache_init(KanjiVramCacheBuf *);
void glyph_cache_set_rect(KanjiVramCacheBuf *, Rect80023E78 *);
void LoadImage(Rect80023E78 *, void *);
void DrawSync(int);

void init_kanji_vram_cache(Rect80023E78 *a0, unsigned int a1)
{
    Rect80023E78 clut_r;
    Rect80023E78 tex_r;
    Rect80023E78 page_rect;
    register KanjiVramCacheBuf *tb __asm__("$6");

    crt_memset(g_gtmenu_glyph_vram_clear_buf, 0, (a0->w * a0->h) * 2);
    clut_r.x = a1;
    clut_r.y = (int)a1 >> 16;
    clut_r.w = 16;
    clut_r.h = 1;
    page_rect.x = a0->x;
    page_rect.y = a0->y;
    page_rect.w = 64;
    page_rect.h = 256;
    tex_r = page_rect;
    glyph_cache_init(&g_gtmenu_glyph_cache_state);
    {
        register KanjiVramCacheBuf *tb_arg __asm__("$4");
        register unsigned short cx __asm__("$2");
        register unsigned char *data __asm__("$3");
        tb = &g_gtmenu_glyph_cache_state;
        __asm__("" : "=r"(tb) : "0"(tb));
        tb_arg = tb;
        __asm__("" : "=r"(tb_arg) : "0"(tb_arg));
        cx = clut_r.x;
        __asm__("" : "=r"(cx) : "0"(cx));
        data = tb->data;
        __asm__("" : "=r"(data) : "0"(data));
        g_gtmenu_glyph_cache_state.start = data;
        g_gtmenu_glyph_cache_state.cur = data;
        tb->end = data + 8192;
        __asm__("" : : : "memory");
        {
            register unsigned short cy __asm__("$3") = clut_r.y;
            __asm__("" : "=r"(cy) : "0"(cy));
            g_gtmenu_glyph_cache_state.clut = ((short)cx >> 4) | (cy << 6);
        }
        glyph_cache_set_rect(tb_arg, &tex_r);
    }
    LoadImage(&clut_r, k_gtmenu_grayscale_clut16);
    DrawSync(0);
}
