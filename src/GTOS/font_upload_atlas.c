/* Font atlas: unpacks a 64x256 texture page into VRAM and points the font
   record at it, with its CLUT, draw mode and the unmodulated (0x80) sprite colour. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
typedef struct {
    int glyphs_reserved;
    int kerns_reserved;
    unsigned short clut;
    unsigned int tp_id : 5;
    unsigned int abr : 2;
    unsigned int tp : 2;
    unsigned int pad_tp : 7;
    unsigned char r, g, b, code;
    int cursor_state_reserved[4];
} TexInfo;
void *lz77_decompress(void *, void *, int);
void crt_memset();

void font_upload_atlas(TexInfo *font, unsigned int page, void *src)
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
    LoadImage(&rect, lz77_decompress(buf, src, 0x8000));
    crt_memset(font, 0, 32);
    {
        register unsigned int col __asm__("$7");  /* kept: the plain form compiles differently; cause not established */
        font->clut = (tx >> 4) | (ty << 6);
        font->code = 0x64;
        font->tp_id = page;
        font->abr = 1;
        font->tp = 0;
        col = 0x80808000;
        __asm__ volatile("swl %0, 14(%1)" : : "r"(col), "r"(font) : "memory");
    }
    DrawSync(0);
}
