#ifndef FONT_GLYPH_H
#define FONT_GLYPH_H

/* One glyph of a font table: atlas uv (u | v << 8), advance, and wh as (h << 16) | w. */
struct FontGlyph {
    unsigned short uv;
    short adv;
    unsigned int wh;
};

#endif
