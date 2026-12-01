#include "texture_sprite.h"
struct TabBarDrawItem {
    unsigned char kind;
    char pad[3];
    TextureSprite *img;
    int arg;
};
void draw_sprite_scaled();
void draw_sprite();
int menu_gray_color(int);
void font_set_tint(int);
void font_set_face(int);
void font_set_mode(int);
int font_string_width(int, char *);
void font_print_string(int, int, int, char *);

static void draw_tab_bar_item(int a0, struct TabBarDrawItem *a1, int a2, int a3, int a4)
{
    switch (a1->kind & 0x3f) {
    case 0: {
        TextureSprite *img = a1->img;
        int scale = a1->arg;
        draw_sprite_scaled(
            img,
            a0,
            a2 - ((scale * (img->w >> 1)) >> 7),
            a3 - ((scale * (img->h >> 1)) >> 7),
            a4,
            scale
        );
        break;
    }
    case 1: {
        TextureSprite *img = a1->img;
        draw_sprite(img, a0, a2 - (img->w >> 1), a3 - (img->h >> 1), a4);
        break;
    }
    case 2: {
        char *str;
        TextureSprite *img;
        int w;
        int x, y;
        int ih;
        font_set_tint(menu_gray_color(a4));
        font_set_face(2);
        font_set_mode(2);
        str = (char *)a1->arg;
        img = a1->img;
        w = font_string_width(2, str);
        x = a2 - ((w + img->w) >> 1);
        ih = img->h;
        y = a3 - (ih >> 1);
        font_print_string(a0, x + img->w, y, str);
        draw_sprite(img, a0, x, y, a4);
        break;
    }
    }
}
asm("\t.globl\tmenu_list_draw_item\nmenu_list_draw_item = draw_tab_bar_item\n");
