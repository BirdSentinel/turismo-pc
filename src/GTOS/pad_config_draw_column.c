#include "texture_sprite.h"
extern TextureSprite k_gtos_ctrl_button_sprites[];
void draw_sprite(char *, int, int, int, int);
void bmp_font_select(int);
int menu_palette_color(int, int);
void bmp_font_set_color(int);
void bmp_font_draw_string(int, int, int, char *);

static void pad_draw_button_icon(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    int col = 3;
    char *s;

    if (a5 != 2) {
        switch (a0) {
        case 14: a0 = 0; break;
        case 15: a0 = 1; break;
        case 12: a0 = 2; break;
        case 13: a0 = 3; break;
        case 4:  a0 = 18; break;
        case 6:  a0 = 19; break;
        case 7:  a0 = 20; break;
        case 5:  a0 = 21; break;
        case 11: a2 -= 8; a0 = 30; break;
        case 9:  a2 -= 8; a0 = 31; break;
        case 10: a2 -= 8; a0 = 28; break;
        case 8:  a2 -= 8; a0 = 29; break;
        case 17:
            if (a6 >= 5) { a2 -= 8; a0 = 13 - a7; }
            else         { a2 -= 8; a0 = a7 + 12; }
            break;
        case 16:
            if (a6 >= 5) { a2 -= 8; a0 = 15 - a7; }
            else         { a2 -= 8; a0 = a7 + 14; }
            break;
        case 19:
            if (a6 >= 5) { a2 -= 8; a0 = 7 - a7; }
            else         { a2 -= 8; a0 = a7 + 6; }
            break;
        case 18:
            if (a6 >= 5) { a2 -= 8; a0 = 9 - a7; }
            else         { a2 -= 8; a0 = a7 + 8; }
            break;
        default:
            return;
        }
        { char *b = (char *)k_gtos_ctrl_button_sprites; draw_sprite(b + (a0 << 4), a1, a2, a3, a4 >> 1); }
    } else {
        a2 += 4;
        switch (a0) {
        case 14:
        case 17:
            a0 = 4;
            goto draw_spr;
        case 15:
        case 18:
            a0 = 5;
            goto draw_spr;
        case 4:
            a0 = 18;
            goto draw_spr;
        case 6:
            a0 = 19;
            goto draw_spr;
        case 7:
            a0 = 20;
            goto draw_spr;
        case 5:
            a0 = 21;
        draw_spr:
            { char *b = (char *)k_gtos_ctrl_button_sprites; draw_sprite(b + (a0 << 4), a1, a2 - 4, a3, a4 >> 1); }
            return;
        case 13:
            s = "A";
            col = 5;
            break;
        case 12:
            s = "B";
            col = 5;
            break;
        case 10:
        case 19:
            s = "L";
            break;
        case 11:
            s = "R";
            break;
        case 8:
            s = "L2";
            break;
        case 9:
            s = "R2";
            break;
        default:
            return;
        }
        bmp_font_select(2);
        bmp_font_set_color(menu_palette_color(col, a4 >> 1));
        bmp_font_draw_string(a1, a2, a3, s);
    }
}

extern unsigned char g_gtos_pad_cfg_dev_kind[];
extern signed char g_gtos_pad_cfg_edit_focus;
extern signed char blink_on;
extern char k_gtos_str_exit_jp[];
extern char k_gtos_jp_opt_default_label[];
int menu_pulse_channel(int, int);
void draw_arrow_left(int, int, int, int);
void draw_arrow_right(int, int, int, int);
int pack_gray_rgb(int);
int font_text_width_spaced(int, char *, int);
void pad_draw_steer_binding(int, int, int, int, int, int, int, int, int);
static void pad_draw_button_icon(int, int, int, int, int, int, int, int);
void pad_draw_analog_callout(int, int, int, int, int, int, int, int);

void pad_config_draw_column(int a0, int a1, int a2, int a3, short *a4, unsigned char *a5, int a6, int a7, int a8, int a9)
{
    int alphas[11];
    unsigned char sub = 0;
    int kind = g_gtos_pad_cfg_dev_kind[a6];
    int i;
    unsigned char *cfg;
    int x;

    g_gtos_pad_cfg_edit_focus = a9;
    for (i = 0; i < 11; i++) {
        alphas[i] = a3;
        if ((i == a7) & (g_gtos_pad_cfg_edit_focus != 0)) {
            alphas[i] = menu_pulse_channel(0, a3);
        }
    }
    if (kind == 0) {
        alphas[2] >>= 1;
    }
    switch (kind) {
    case 0:
        cfg = a5 + 1;
        break;
    case 2:
        cfg = a5 + 10;
        break;
    case 1:
        cfg = a5 + 26;
        sub = a5[39];
        if ((blink_on != 0) & (g_gtos_pad_cfg_edit_focus != 0)) {
            int y = a4[52] + 16;
            draw_arrow_left(a0, a1 - 16, y, menu_palette_color(0, a3));
            draw_arrow_right(a0, a1 + 32, y, menu_palette_color(0, a3));
        }
        break;
    default:
        goto draw_label;
    }
    if (g_gtos_pad_cfg_edit_focus != 0) {
        int w0, w1;
        bmp_font_select(1);
        bmp_font_set_color(pack_gray_rgb(alphas[0] >> 1));
        w0 = font_text_width_spaced(1, k_gtos_str_exit_jp, 0);
        bmp_font_draw_string(a0, a1 - (w0 = (w0 >> 1) - 4), a4[51] - 20, k_gtos_str_exit_jp);
        bmp_font_set_color(pack_gray_rgb(alphas[1] >> 1));
        w1 = font_text_width_spaced(1, k_gtos_jp_opt_default_label, 0);
        bmp_font_draw_string(a0, a1 - (w1 = (w1 >> 1) - 4), a4[51] - 12, k_gtos_jp_opt_default_label);
    }
    pad_draw_steer_binding(cfg[2], a0, a1, a2, a4[51], alphas[2], kind, a3 >> 1, a6);
    pad_draw_button_icon(cfg[3], a0, a1, a4[52], alphas[3], kind, sub, 0);
    pad_draw_button_icon(cfg[4], a0, a1, a4[53], alphas[4], kind, sub, 1);
    pad_draw_button_icon(cfg[5], a0, a1, a4[54], alphas[5], kind, sub, 0);
    pad_draw_button_icon(cfg[8], a0, a1, a4[55], alphas[6], kind, sub, 0);
    pad_draw_button_icon(cfg[6], a0, a1, a4[56], alphas[7], kind, sub, 0);
    pad_draw_button_icon(cfg[7], a0, a1, a4[57], alphas[8], kind, sub, 0);
    pad_draw_button_icon(cfg[0], a0, a1, a4[58], alphas[9], kind, sub, 0);
    pad_draw_button_icon(cfg[1], a0, a1, a4[59], alphas[10], kind, sub, 0);
    pad_draw_analog_callout(cfg[3], a0, a1, a2, a4[52], a3 >> 1, kind, a6);
draw_label:
    x = (a6 != 0) ? (a1 + 8) : (a1 - 52);
    if (kind < 3) {
        draw_sprite((char *)&k_gtos_ctrl_button_sprites[25] + kind * 16, a0, x, a2 + 162, a3 >> 2);
    }
}
