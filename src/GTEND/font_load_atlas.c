/* Unpacks a 64x256 font texture into VRAM texture page `page` and points the
   font's sprite at it: its CLUT, texture page and a neutral colour. */

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "font.h"

void *lzss_decompress(void *, void *, int);
void crt_memset(void *, int, int);

void font_load_atlas(FontState *font, unsigned int page, void *src)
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
    LoadImage(&rect, lzss_decompress(buf, src, 0x8000));
    crt_memset(font, 0, sizeof(FontState));
    {
        register unsigned int col __asm__("$7");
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
