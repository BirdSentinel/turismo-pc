#include "menu_font.h"

extern MenuFont g_gtmenu_ascii_font_state;
extern MenuFont g_gtmenu_kanji_font_state;
extern unsigned short g_gtmenu_ascii_font_base_clut;
extern unsigned char k_gtmenu_font0_glyphs[];
extern unsigned char k_gtmenu_font0_kern_rows[];
extern unsigned char menuFont24Data[];
extern unsigned char k_gtmenu_font1_kern_rows[];
extern unsigned char k_gtmenu_font2_glyphs[];
extern unsigned char k_gtmenu_font2_kern_rows[];
extern unsigned char k_gtmenu_font3_glyphs[];
extern unsigned char k_gtmenu_font3_kern_rows[];

void menu_font_select(int id)
{
    register unsigned short clut __asm__("$5");
    register MenuFont *f20 __asm__("$6");
    register MenuFont *f00 __asm__("$9");
    MenuFont *f;
    void *glyphs;
    void *kerning;
    unsigned short height;

    clut = g_gtmenu_ascii_font_base_clut;
    f20 = &g_gtmenu_ascii_font_state;
    f00 = &g_gtmenu_kanji_font_state;
    __asm__("" : "=r"(clut), "=r"(f20), "=r"(f00) : "0"(clut), "1"(f20), "2"(f00));
    switch (id) {
    case 1:
        f = f20;
        clut += 64;
        glyphs = menuFont24Data;
        kerning = k_gtmenu_font1_kern_rows;
        height = 24;
        break;
    case 0:
        f = f20;
        glyphs = k_gtmenu_font0_glyphs;
        kerning = k_gtmenu_font0_kern_rows;
        height = 16;
        break;
    case 2:
        f = f00;
        glyphs = k_gtmenu_font2_glyphs;
        kerning = k_gtmenu_font2_kern_rows;
        f00->color = f20->color;
        clut = f->base_clut;
        height = 20;
        break;
    case 3:
        f = f00;
        glyphs = k_gtmenu_font3_glyphs;
        f00->color = f20->color;
        kerning = k_gtmenu_font3_kern_rows;
        clut = f->base_clut + 64;
        height = 20;
        break;
    default:
        return;
    }
    f->id = id;
    f->glyphs = glyphs;
    f->kerning = kerning;
    f->height = height;
    f->clut = clut;
}
