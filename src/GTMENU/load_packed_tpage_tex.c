/* Load a menu font's packed 64x256 texture page into VRAM and point the font's CLUT, tpage and colour at it. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
/* The head of a MenuFont (menu_font.h) with its tpage spelt as GPU bit-fields. */
typedef struct {
    void *glyphs;
    unsigned int **kerning;
    unsigned short base_clut;
    unsigned int tp_id : 5;
    unsigned int abr : 2;
    unsigned int tp : 2;
    unsigned int pad_tp : 7;
    unsigned char r, g, b, code;
    int pen_and_render_state[4];
} MenuFontPage;
void *pslz_decompress(void *, void *, int);
void crt_memset(void *, int, int);

void load_packed_tpage_tex(MenuFontPage *font, unsigned int page, void *src)
{
    RECT rect;
    unsigned char buf[0x8000];
    unsigned int tx = (page & 0xf) << 6;
    unsigned int ty = (page >> 4) << 8;

    rect.w = 64;
    rect.x = tx;
    rect.y = ty;
    rect.h = 256;
    DrawSync(0);
    LoadImage(&rect, pslz_decompress(buf, src, 0x8000));
    crt_memset(font, 0, 32);
    {
        register unsigned int col __asm__("$7");
        font->base_clut = (tx >> 4) | (ty << 6);
        font->code = 0x64;
        font->tp_id = page;
        font->abr = 1;
        font->tp = 0;
        col = 0x80808000;
        /* kept: the plain form compiles differently; cause not established */
        __asm__ volatile("swl %0, 14(%1)" : : "r"(col), "r"(font) : "memory");
    }
    DrawSync(0);
}
