#ifndef FONT_H
#define FONT_H

/* The font in use: its glyph tables, its texture in VRAM and the sprite its
   glyphs are drawn with. */
typedef struct FontState {
    char *glyphs;
    char *kerns;
    unsigned short clut;            /* font 0's CLUT; font n's is n rows below */
    unsigned int tp_id : 5;         /* texture page word */
    unsigned int abr : 2;
    unsigned int tp : 2;
    unsigned int pad_tp : 7;
    unsigned char r, g, b, code;    /* the glyph sprite's colour and GPU code */
    short origin_x, origin_y;       /* where font_set_pos starts the text */
    void *ot;                       /* the primitive the next glyph links after */
    unsigned short font_clut;       /* the selected font's CLUT */
    short font;
    short cursor_x;                 /* mono cursor, from origin_x */
    short width;                    /* mono cursor advance per glyph */
} FontState;

#endif
