#ifndef TEXTURE_SPRITE_H
#define TEXTURE_SPRITE_H

/* uvclut: u in bits 0-7, v in 8-15, CLUT in 16-31; wh: (h << 16) | w */
typedef struct {
    short tpage;
    unsigned short pad;
    unsigned int uvclut;
    unsigned short w;
    unsigned short h;
    unsigned int wh;
} TextureSprite;

/* The POLY_FT4 packet draw_sprite_scaled builds, written a word at a time. */
struct PolyFT4 {
    unsigned int tag;
    unsigned int code;
    short x0, y0;
    unsigned int uv0;
    short x1, y1;
    unsigned int uv1;
    short x2, y2;
    unsigned int uv2;
    short x3, y3;
    unsigned int uv3;
};

extern TextureSprite g_gtos_car_spinner_sprite;

#endif
