#include "texture_sprite.h"
struct Item {
    unsigned char flags;
    char pad[3];
    TextureSprite *spr;
    int val;
};
void draw_sprite_scaled(TextureSprite *, int, int, int, int, int);
void draw_sprite(TextureSprite *, int, int, int, int);
int pack_gray_rgb(int);
void bmp_font_set_color(int);
void bmp_font_select(int);
void font_set_code(int);
int font_string_width_gtos(int, char *);
void bmp_font_draw_string(int, int, int, char *);

void menu_list_draw_item(int a0, struct Item *a1, int a2, int a3, int a4)
{
    switch (a1->flags & 0x3f) {
    case 0: {
        TextureSprite *s = a1->spr;
        int sc = a1->val;
        draw_sprite_scaled(s, a0, a2 - ((sc * (s->w >> 1)) >> 7), a3 - ((sc * (s->h >> 1)) >> 7), a4, sc);
        break;
    }
    case 1: {
        TextureSprite *s = a1->spr;
        draw_sprite(s, a0, a2 - (s->w >> 1), a3 - (s->h >> 1), a4);
        break;
    }
    case 2: {
        char *txt;
        TextureSprite *s;
        int w, x, y, h;
        bmp_font_set_color(pack_gray_rgb(a4));
        bmp_font_select(2);
        font_set_code(2);
        txt = (char *)a1->val;
        s = a1->spr;
        w = font_string_width_gtos(2, txt);
        h = s->h;
        x = a2 - ((w + s->w) >> 1);
        y = a3 - (h >> 1);
        bmp_font_draw_string(a0, x + s->w, y, txt);
        draw_sprite(s, a0, x, y, a4);
        break;
    }
    }
}
