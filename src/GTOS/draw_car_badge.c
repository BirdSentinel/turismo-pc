#include "texture_sprite.h"
#if defined(VERSION_US) || defined(VERSION_EU)
TextureSprite g_gtos_arcade_maker_logo_sprites[21] = {
    { 0x1f, 0, 0x7c3e1888, 120, 24, (24 << 16) | 120 },
    { 0x1f, 0, 0x7c3f3000, 160, 24, (24 << 16) | 160 },
    { 0x1f, 0, 0x7c7c4800, 112, 24, (24 << 16) | 112 },
    { 0x1f, 0, 0x7c7d6000, 160, 24, (24 << 16) | 160 },
    { 0x1f, 0, 0x7c7e7800, 232, 24, (24 << 16) | 232 },
    { 0x1f, 0, 0x7c7f9000, 216, 24, (24 << 16) | 216 },
    { 0x1f, 0, 0x7c3d1800, 136, 24, (24 << 16) | 136 },
    { 0x1f, 0, 0x7c3c0000, 168, 24, (24 << 16) | 168 },
    { 0x1f, 0, 0x7cbc4870, 144, 24, (24 << 16) | 144 },
    { 0x1f, 0, 0x7cbe30a0, 96, 24, (24 << 16) | 96 },
    { 0x1f, 0, 0x7cbda800, 152, 24, (24 << 16) | 152 },
    { 0x1f, 0, 0x7cbfc000, 160, 24, (24 << 16) | 160 },
    { 0x1f, 0, 0x7cfcd800, 120, 24, (24 << 16) | 120 },
    { 0x1f, 0, 0x7e3d60f0, 16, 16, (16 << 16) | 16 },
    { 0x1f, 0, 0x7e3e70f0, 16, 16, (16 << 16) | 16 },
    { 0x1f, 0, 0x7e3f80e8, 16, 16, (16 << 16) | 16 },
    { 0x1f, 0, 0x7e7cd0a0, 16, 16, (16 << 16) | 16 },
    { 0x1f, 0, 0x7e7dd0b0, 16, 16, (16 << 16) | 16 },
    { 0x1f, 0, 0x7e7ed0c0, 16, 16, (16 << 16) | 16 },
    { 0x1f, 0, 0x7e7fd0d0, 16, 16, (16 << 16) | 16 },
    { 0x1f, 0, 0x7ebcd0e0, 16, 16, (16 << 16) | 16 },
};
TextureSprite g_gtos_arcade_car_badge_sprites[3] = {
    { 0x1f, 0, 0x7dbe00a8, 88, 16, (16 << 16) | 88 },
    { 0x1f, 0, 0x7dbf60a0, 40, 24, (24 << 16) | 40 },
    { 0x1f, 0, 0x7dfc60c8, 40, 24, (24 << 16) | 40 },
};
asm(
    "\t.globl\tg_gtos_arcade_maker_sprites_us\ng_gtos_arcade_maker_sprites_us = g_gtos_arcade_maker_logo_sprites + 16\n"
#ifdef VERSION_EU
    "\t.globl\tg_gtos_arcade_maker_sprites_eu\ng_gtos_arcade_maker_sprites_eu = g_gtos_arcade_maker_logo_sprites + 16\n"
#endif
);
#else
extern TextureSprite g_gtos_arcade_car_badge_sprites[];
#endif
void draw_sprite(TextureSprite *, int, int, int, int);

void draw_car_badge(int a0, int a1, int a2, int a3, int a4)
{
    switch (a0) {
    case 0:
        break;
    case 1:
        draw_sprite(&g_gtos_arcade_car_badge_sprites[0], a1, a2 - g_gtos_arcade_car_badge_sprites[0].w, a3, a4);
        break;
    case 2:
        draw_sprite(&g_gtos_arcade_car_badge_sprites[1], a1, a2 - g_gtos_arcade_car_badge_sprites[1].w, a3, a4);
        break;
    case 3:
        draw_sprite(&g_gtos_arcade_car_badge_sprites[2], a1, a2 - g_gtos_arcade_car_badge_sprites[2].w, a3, a4);
        break;
    case 4:
        draw_sprite(&g_gtos_arcade_car_badge_sprites[1], a1, a2 - g_gtos_arcade_car_badge_sprites[1].w - g_gtos_arcade_car_badge_sprites[0].w, a3, a4);
        draw_sprite(&g_gtos_arcade_car_badge_sprites[0], a1, a2 - g_gtos_arcade_car_badge_sprites[0].w, a3, a4);
        break;
    }
}

/* Arcade car-select spec panel: a car's power, drivetrain icon and class letter. */
#include "car_spec.h"

extern TextureSprite g_gtos_arcade_drivetrain_sprites[];
int pack_gray_rgb();
void draw_text_spaced();
void format_power();
void draw_sprite();
int draw_text_kerned();
int font_text_width_spaced();
void bmp_font_select();
void font_set_code();
void bmp_font_set_color();
int bmp_font_draw_string();

extern const char k_gtos_str_ps_unit_jp[];
extern const char k_gtos_jp_car_class_label[];

void draw_car_specs(int ot, int maker, int car, int x, int y, int label_x, int label_y, int shade, int small)
{
    int label_font;
    int class_font;
    CarSpec *spec;
    unsigned char flags;
    int color;
    int power;
    char text[16];
    TextureSprite *sprite;
    char *sprites;
    const char *label;
    int label_width;

    if (small == 0) {
        label_font = 2;
        class_font = 3;
    } else {
        label_font = 1;
        class_font = 2;
    }
    spec = (CarSpec *)(car * 10 + maker * 40 + (int)g_gtos_arcade_car_spec_table);
    flags = spec->flags;
    color = pack_gray_rgb(shade);
    bmp_font_set_color(color);
    bmp_font_select(2);
    font_set_code(0);
    power = spec->power;
    format_power(text, power, k_gtos_str_ps_unit_jp);
    draw_text_spaced(ot, x, y, text, 10, 2);
    sprites = (char *)g_gtos_arcade_drivetrain_sprites;
    sprite = (TextureSprite *)(sprites + (flags & 0x30));
    draw_sprite(sprite, ot, x - sprite->w, y, shade);
    text[0] = (flags >> 6) + 'A';
    text[1] = 0;
    color = pack_gray_rgb(shade >> 1);
    bmp_font_set_color(color);
    bmp_font_select(label_font);
    label = k_gtos_jp_car_class_label;
    draw_text_kerned(ot, label_x, label_y, label, 0);
    label_width = font_text_width_spaced(label_font, label, 0);
    bmp_font_select(class_font);
    color = pack_gray_rgb(shade);
    bmp_font_set_color(color);
    bmp_font_draw_string(ot, label_x + label_width + 2, label_y - 7, text);
}

#if defined(VERSION_US) || defined(VERSION_EU)
TextureSprite g_gtos_arcade_drivetrain_sprites[4] = {
    { 31, 0, 0x7dfda898u, 48, 16, 0x00100030u },
    { 31, 0, 0x7dfeb0c8u, 48, 16, 0x00100030u },
    { 31, 0, 0x7dffc0a0u, 48, 16, 0x00100030u },
    { 31, 0, 0x7e3cc0d0u, 48, 16, 0x00100030u },
};

unsigned char k_gtos_arcade_maker_car_counts[12] = { 4, 4, 4, 4, 2, 4, 4, 4, 3, 3, 0, 0 };

char g_gtos_arcade_car_spec_table[400] = {
    0, 48, -51, -1, -1, 0, 15, 0, 24, 1,
    0, 16, -51, -51, -101, 0, 14, 0, 24, 1,
    0, 80, -101, -101, -101, 0, 12, 0, -51, 0,
    0, -128, 105, 55, -101, 0, 13, 0, -106, 0,
    1, 32, -51, -1, -1, 0, 6, 0, 24, 1,
    1, 64, -101, -101, -101, 0, 7, 0, -56, 0,
    1, 64, -101, 105, -1, 0, 5, 0, -56, 0,
    1, -128, 105, 105, -101, 0, 4, 0, -86, 0,
    2, 18, -51, -1, -1, 0, 0, 0, 9, 1,
    2, 80, 105, -101, -51, 0, 1, 0, -41, 0,
    2, -112, 55, 55, -51, 0, 2, 0, -126, 0,
    2, -112, 105, 105, -51, 0, 3, 0, -126, 0,
    3, 50, -51, -1, -51, 0, 9, 0, 24, 1,
    3, 64, -101, -1, -1, 0, 10, 0, -26, 0,
    3, 64, -101, -101, -1, 0, 8, 0, -56, 0,
    3, -128, 105, 105, -51, 0, 11, 0, -81, 0,
    4, 16, -51, -1, 105, 0, 24, 0, 84, 1,
    4, 16, -51, -1, 105, 0, 25, 0, 84, 1,
    4, 16, -1, -1, -1, 0, 24, 0, 24, 1,
    4, 16, -1, -1, -1, 0, 24, 0, 24, 1,
    5, 16, -51, -51, 105, 0, 31, 0, 33, 1,
    5, 16, -1, -1, -101, 0, 30, 0, 79, 1,
    5, 16, -1, -1, -101, 0, 29, 0, 79, 1,
    5, 16, -1, -1, 55, 0, 32, 0, -71, 1,
    6, 18, -51, -51, -1, 0, 22, 0, 24, 1,
    6, 48, -101, -51, -51, 0, 20, 0, -1, 0,
    6, 32, -51, -51, -1, 0, 21, 0, -11, 0,
    6, 80, 105, -101, -101, 0, 23, 0, -16, 0,
    7, 50, -101, -1, -1, 0, 18, 0, 24, 1,
    7, 50, -101, -101, -51, 0, 16, 0, 24, 1,
    7, 50, -101, -1, -1, 0, 19, 0, 24, 1,
    7, 50, -101, -101, -1, 0, 17, 0, 24, 1,
    10, 16, -1, -1, -51, 0, 28, 0, -33, 0,
    10, 16, -1, -1, -51, 0, 27, 0, -56, 1,
    10, 16, -1, -1, -51, 0, 26, 0, -112, 1,
    10, 16, -1, -1, -1, 0, 27, 0, -57, 1,
    9, 16, -1, -1, -101, 0, 33, 0, 99, 1,
    9, 16, -1, -1, -51, 0, 34, 0, 89, 1,
    9, 16, -1, -1, -51, 0, 35, 0, 84, 1,
    9, 16, -1, -1, -1, 0, 35, 0, 24, 1,
};
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
asm(
    "\t.globl\tk_gtos_arcade_car_badge_base\nk_gtos_arcade_car_badge_base = k_gtos_arcade_maker_car_counts + 4\n"
    "\t.globl\tg_gtos_arcade_car_spec_stats_base\ng_gtos_arcade_car_spec_stats_base = g_gtos_arcade_car_spec_table + 4\n"
    "\t.globl\tg_gtos_car_spec_sprite_idx_04\ng_gtos_car_spec_sprite_idx_04 = g_gtos_arcade_car_spec_table + 40\n"
    "\t.globl\tg_gtos_car_spec_sprite_idx_06\ng_gtos_car_spec_sprite_idx_06 = g_gtos_arcade_car_spec_table + 60\n"
);
#endif

struct Info {
    signed char f0;
    signed char f1;
    short f2;
    short f4;
    short f6;
    short f8;
    unsigned char f10;
    unsigned char f11;
};
struct Car {
    char pad[9];
    unsigned char f9;
};
extern struct Car k_gtos_arcade_car_badge_base[][4];
extern signed char g_gtos_menu_cmd_maker_p1[];
extern signed char g_gtos_car_sel_step_p1[];
void draw_car_badge(int, int, int, int, int);
void draw_car_specs(int, int, int, int, int, int, int, int, int);
void draw_car_stat_bars(int, int, int, int, int, int);

void draw_machine_card_overlay(int a0, struct Info *a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13)
{
    int v;

    v = a1->f11 >> 1;
    if (a1->f1 >= 0) {
        if (a4 != 0) {
            draw_car_badge(k_gtos_arcade_car_badge_base[g_gtos_menu_cmd_maker_p1[a3]][a1->f1].f9 & 0xf, a0, a1->f6 + a5, a6, v);
        }
        if (g_gtos_car_sel_step_p1[a3] == 1) {
            draw_car_specs(a0, g_gtos_menu_cmd_maker_p1[a3], a1->f1, a1->f6 + a7, a8, a1->f6 + a10, a11, v, a9);
            draw_car_stat_bars(a0, a2, a1->f6 + a12, a13, a1->f11, a1->f1);
        }
    }
    v = a1->f10 >> 1;
    if (a4 != 0) {
        draw_car_badge(k_gtos_arcade_car_badge_base[g_gtos_menu_cmd_maker_p1[a3]][a1->f0].f9 & 0xf, a0, a1->f2 + a5, a6, v);
    }
    if (g_gtos_car_sel_step_p1[a3] == 1) {
        draw_car_specs(a0, g_gtos_menu_cmd_maker_p1[a3], a1->f0, a1->f2 + a7, a8, a1->f2 + a10, a11, v, a9);
        draw_car_stat_bars(a0, a2, a1->f2 + a12, a13, a1->f10, a1->f0);
    }
}
