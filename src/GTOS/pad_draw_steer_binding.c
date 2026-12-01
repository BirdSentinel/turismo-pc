#include "texture_sprite.h"

typedef struct { short x0, y0, x1, y1; } __attribute__((aligned(4))) Rect;
static __inline__ void set_rect(Rect *dst, int x0, int y0, int x1, int y1)
{
    Rect t = { x0, y0, x1, y1 };
    *dst = t;
}
extern char k_gtos_jp_ctrl_digital_label[];
extern signed char blink_on;
extern signed char g_gtos_pad_cfg_edit_focus;
extern TextureSprite k_gtos_ctrl_button_sprites[];
void bmp_font_select(int);
int pack_gray_rgb(int);
void bmp_font_set_color(int);
int font_text_width_spaced(int, char *, int);
void bmp_font_draw_string(int, int, int, char *);
void draw_sprite(TextureSprite *, int, int, int, int);
int menu_palette_color(int, int);
void draw_arrow_left(int, int, int, int);
void draw_arrow_right(int, int, int, int);
int menu_pulse_channel(int, int);
void add_line_f2(int, Rect *, int);

void pad_draw_steer_binding(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8)
{
    Rect r;
    Rect *rp;
    int x1;
    register int x2 __asm__("$2");
    register int y __asm__("$16");

    switch (a6) {
    case 0:
    draw_case0_7:
        if (a0 == 7) {
            register int w __asm__("$16");
            register char *s __asm__("$17");
            register int half __asm__("$18");
            bmp_font_select(2);
            half = a5 >> 1;
            bmp_font_set_color(pack_gray_rgb(half));
            {
                register int c2 __asm__("$4") = 2;
                int raw;
                __asm__("" : "=r"(c2) : "0"(c2));
                s = k_gtos_jp_ctrl_digital_label;
                raw = font_text_width_spaced(c2, s, 0);
                {
                    register int draw_ot __asm__("$4") = a1;
                    __asm__("" : "=r"(draw_ot) : "0"(draw_ot));
                    w = raw >> 1;
                    { int x = w - 12; bmp_font_draw_string(draw_ot, a2 - x, a4, s); }
                }
            }
            draw_sprite(&k_gtos_ctrl_button_sprites[23], a1, ({ int _r; __asm__("addiu %0, %0, 4\n\tsubu %1, %3, %0" : "=r"(w), "=r"(_r) : "0"(w), "r"(a2)); _r; }), a4, half);
        }
        break;
    case 1:
        __asm__("" : : "r"(a3), "r"(a3), "r"(a3), "r"(a3), "r"(a3), "r"(a3));
        switch (a0) {
        case 7:
            goto draw_case2_7;
        case 18:
            if ((blink_on != 0) & (g_gtos_pad_cfg_edit_focus != 0)) {
                draw_arrow_left(a1, a2 - 16, a4 + 7, menu_palette_color(0, 255));
                draw_arrow_right(a1, a2 + 32, a4 + 7, menu_palette_color(0, 255));
            }
            draw_sprite(&k_gtos_ctrl_button_sprites[11], a1, a2 - 8, a4, a5 >> 1);
            if (a8 != 0) {
                draw_sprite(&k_gtos_ctrl_button_sprites[32], a1, a2 + 27, a3 + 182, menu_pulse_channel(0, a5 >> 2));
                { int x0 = a2 + 32; __asm__("" : "=r"(x0) : "0"(x0)); y = a4 + 7; x1 = a2 + 56; set_rect(&r, x0, y, x1, y); }
                { int col = menu_palette_color(6, a7); register int p_a0 __asm__("$4") = a1; register Rect *r_s1 __asm__("$17"); __asm__("" : "=r"(p_a0) : "0"(p_a0)); r_s1 = &r; rp = r_s1; add_line_f2(p_a0, r_s1, col); }
                x2 = a2 + 31;
            } else {
                draw_sprite(&k_gtos_ctrl_button_sprites[32], a1, a2 - 33, a3 + 182, menu_pulse_channel(0, a5 >> 2));
                { int x0 = a2 - 16; __asm__("" : "=r"(x0) : "0"(x0)); y = a4 + 7; x1 = a2 - 40; set_rect(&r, x0, y, x1, y); }
                { int col = menu_palette_color(6, a7); register int p_a0 __asm__("$4") = a1; register Rect *r_s1 __asm__("$17"); __asm__("" : "=r"(p_a0) : "0"(p_a0)); r_s1 = &r; rp = r_s1; add_line_f2(p_a0, r_s1, col); }
                x2 = a2 - 29;
            }
            goto draw_diag;
        case 16:
            if ((blink_on != 0) & (g_gtos_pad_cfg_edit_focus != 0)) {
                draw_arrow_left(a1, a2 - 16, a4 + 7, menu_palette_color(0, 255));
                draw_arrow_right(a1, a2 + 32, a4 + 7, menu_palette_color(0, 255));
            }
            draw_sprite(&k_gtos_ctrl_button_sprites[17], a1, a2 - 8, a4, a5 >> 1);
            if (a8 != 0) {
                draw_sprite(&k_gtos_ctrl_button_sprites[32], a1, a2 + 44, a3 + 182, menu_pulse_channel(0, a5 >> 2));
                { int x0 = a2 + 32; __asm__("" : "=r"(x0) : "0"(x0)); y = a4 + 7; x1 = a2 + 56; set_rect(&r, x0, y, x1, y); }
                { int col = menu_palette_color(6, a7); register int p_a0 __asm__("$4") = a1; register Rect *r_s1 __asm__("$17"); __asm__("" : "=r"(p_a0) : "0"(p_a0)); r_s1 = &r; rp = r_s1; add_line_f2(p_a0, r_s1, col); }
                x2 = a2 + 48;
            } else {
                draw_sprite(&k_gtos_ctrl_button_sprites[32], a1, a2 - 16, a3 + 182, menu_pulse_channel(0, a5 >> 2));
                y = a4 + 7;
                x1 = a2 - 40;
                set_rect(&r, a2 - 16, y, x1, y);
                { int col = menu_palette_color(6, a7); register int p_a0 __asm__("$4") = a1; register Rect *r_s1 __asm__("$17"); __asm__("" : "=r"(p_a0) : "0"(p_a0)); r_s1 = &r; rp = r_s1; add_line_f2(p_a0, r_s1, col); }
                x2 = a2 - 12;
            }
        draw_diag:
            { register int y2 __asm__("$3") = a3 + 186; __asm__("" : "=r"(y2) : "0"(y2)); set_rect(&r, x1, y, x2, y2); }
            add_line_f2(a1, rp, menu_palette_color(6, a7));
            break;
        }
        break;
    case 2:
        switch (a0) {
        case 7:
        draw_case2_7:
            if ((blink_on != 0) & (g_gtos_pad_cfg_edit_focus != 0)) {
                register int w __asm__("$16") = font_text_width_spaced(2, k_gtos_jp_ctrl_digital_label, 0);
                int col = menu_palette_color(0, 255);
                register int p_a0 __asm__("$4") = a1;
                register int y7 __asm__("$17");
                int right_arrow_color;
                __asm__("" : "=r"(p_a0) : "0"(p_a0));
                w = (w >> 1) + 12;
                {
                    int x1_ = a2 - w;
                    __asm__("" : "=r"(x1_) : "0"(x1_));
                    y7 = a4 + 7;
                    draw_arrow_left(p_a0, x1_, y7, col);
                }
                right_arrow_color = menu_palette_color(0, 255);
                {
                    register int p2 __asm__("$4") = a1;
                    __asm__("" : "=r"(p2) : "0"(p2));
                    w = a2 + w;
                    draw_arrow_right(p2, w + 16, y7, right_arrow_color);
                }
            }
            goto draw_case0_7;
        case 16:
            if ((blink_on != 0) & (g_gtos_pad_cfg_edit_focus != 0)) {
                draw_arrow_left(a1, a2 - 16, a4 + 7, menu_palette_color(0, 255));
                draw_arrow_right(a1, a2 + 32, a4 + 7, menu_palette_color(0, 255));
            }
            draw_sprite(&k_gtos_ctrl_button_sprites[24], a1, a2 - 8, a4, a5 >> 1);
            break;
        }
        break;
    }
}

void draw_sprite(TextureSprite *, int, int, int, int);

void pad_draw_analog_callout(int kind, int list, int x, int y, int top, int shade, int enabled, int right)
{
    Rect line;
    short coord0, coord1;
    int end;
    y += 186;
    if (enabled != 1)
        return;
    switch (kind) {
    case 16:
    case 17:
        if (right) {
            coord1 = x + 40;
            end = x + 48;
            coord0 = top + 16;
        } else {
            coord1 = x - 24;
            end = x - 12;
            coord0 = top + 16;
        }
        {
            Rect points = { coord1, coord0, end, y };
            line = points;
        }
        draw_sprite((char *)&k_gtos_ctrl_button_sprites[32], list, end - 4, y - 4, menu_pulse_channel(0, shade >> 1));
        add_line_f2(list, &line, menu_palette_color(6, shade));
        break;
    case 18:
    case 19:
        if (right) {
            coord1 = x + 40;
            end = x + 31;
            coord0 = top + 16;
        } else {
            coord1 = x - 24;
            end = x - 29;
            coord0 = top + 16;
        }
        {
            Rect points = { coord1, coord0, end, y };
            line = points;
        }
        draw_sprite((char *)&k_gtos_ctrl_button_sprites[32], list, end - 4, y - 4, menu_pulse_channel(0, shade >> 1));
        add_line_f2(list, &line, menu_palette_color(6, shade));
        break;
    default:
        return;
    }
    {
        short height;
        if (right) {
            coord0 = x + 32;
            height = top + 16;
            coord1 = x + 40;
        } else {
            coord0 = x - 16;
            height = top + 16;
            coord1 = x - 24;
        }
        {
            Rect points = { coord0, height, coord1, height };
            line = points;
        }
    }
    add_line_f2(list, &line, menu_palette_color(6, shade));
}
