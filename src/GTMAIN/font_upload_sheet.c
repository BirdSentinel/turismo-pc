/* Font sheets: one 64x256 texture page of glyphs unpacked into VRAM, and the sprite template that draws from it. */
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
void *lz_decompress(void *, void *, int);
void crt_memset(void *, int, int);

void font_upload_sheet(TexInfo *info, unsigned int page, void *src)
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
    LoadImage(&rect, lz_decompress(buf, src, 0x8000));
    crt_memset(info, 0, 32);
    {
        register unsigned int col __asm__("$7");
        info->clut = (tx >> 4) | (ty << 6);
        info->code = 0x64;
        info->tp_id = page;
        info->abr = 1;
        info->tp = 0;
        col = 0x80808000;
        /* kept: the plain form compiles differently; cause not established */
        __asm__ volatile("swl %0, 14(%1)" : : "r"(col), "r"(info) : "memory");
    }
    DrawSync(0);
}
