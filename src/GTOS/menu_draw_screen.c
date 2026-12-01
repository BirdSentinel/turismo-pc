#include "font_glyph.h"

typedef struct {
    unsigned char before_tpage_padding;
    unsigned char tpage;
    unsigned char before_wh_padding[6];
    unsigned int wh;
    unsigned int uv;
} IconInfo;

typedef struct {
    char lead_padding[1];
    signed char align;
    char after_align_padding[2];
    char *str;
    int u08;
    int u0c;
    int u10;
    int u14;
    unsigned char u18;
} HeaderEntry;

typedef struct {
    char lead_padding[152];
    unsigned char *u98;
    char pad9c[28];
    unsigned int *ot;
    HeaderEntry *alt_entry;
    HeaderEntry *entries[16];
    signed char cur_idx;
    unsigned char after_cur_idx_padding;
    unsigned char u102;
    char before_mode_flag_padding[15];
    unsigned char u112;
} MenuCtx;

typedef union {
    struct {
        short left;
        short top;
        short right;
        short bottom;
    } edge;
    unsigned int words[2];
} MenuDrawRect;

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern struct FontGlyph k_gtmain_ui_font_glyphs[];
extern unsigned short g_gtmain_ui_font_clut_id;
#endif
extern IconInfo k_gtos_frontend_icon_table[];
extern int g_gtmain_active_draw_buf_idx;

int menu_palette_color(int, int);
#if defined(VERSION_US) || defined(VERSION_EU)
int draw_text_kerned(int, int, int, int, int);
int font_text_width_spaced(int, int, int);
#else
int font_text_width(unsigned char *);
#endif
void call_draw_callback(int, int, int, int, int, int);
void *add_draw_mode(unsigned int *, unsigned short);
void *add_rect_f4(unsigned int *, unsigned int *, unsigned int);
void *add_sprt(unsigned int *, unsigned int, unsigned int, unsigned int, unsigned int);
void bmp_font_select(int);
void font_set_code(int);
void bmp_font_set_color(unsigned int);
int font_string_width_gtos(int, char *);
int bmp_font_draw_string(int, int, int, int);
void *add_draw_area(unsigned int *, unsigned int, unsigned int, unsigned int);

static __inline__ void draw_box_ot(MenuDrawRect *dst, unsigned int *ot, short left, short top, short right, short bottom, unsigned int col)
{
    MenuDrawRect t = { { left, top, right, bottom } };
    *dst = t;
    add_rect_f4(ot, dst->words, col);
}

static __inline__ void set_rect(MenuDrawRect *dst, short left, short top, short right, short bottom)
{
    MenuDrawRect t = { { left, top, right, bottom } };
    *dst = t;
}

#define DRAW_LINE(ot_, x0_, y0_, x1_, y1_, col_) { \
    set_rect(&box, (x0_), (y0_), (x1_), (y1_)); \
    add_rect_f4((ot_), box.words, (col_)); \
}

#define DRAW_BAR(ot_, x0_, y0_, x1_, y1_, col_) do { \
    set_rect(&box, (x0_), (y0_), (x1_), (y1_)); \
    add_rect_f4((ot_), box.words, (col_)); \
} while (0)

void menu_draw_screen(MenuCtx *ctx, int x_off, int y_off, int mode)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    MenuDrawRect box;
    unsigned int *ot;
    int fb_y;
    HeaderEntry *entry;
    int centered;
    unsigned char flag;
    int t;
    char *str;
    int w;
    int y;
    int x;
    unsigned int col;
    int bright;

    ot = ctx->ot + 1;
    fb_y = (g_gtmain_active_draw_buf_idx == 0) ? 240 : 0;
    flag = ctx->u112;
    t = y_off;
    if (y_off < 0) {
        t = -y_off;
    }
    if (t > 180) {
        t = 180;
    }
    t = ((180 - t) * 255) / 180;

    entry = ctx->entries[ctx->cur_idx];
    if (mode == 1) {
        entry = ctx->alt_entry;
    }
    str = entry->str;
    if (str != 0) {
        centered = 0;
        if (flag == 0) {
            w = font_text_width_spaced(3, (int)str, 0);
            {
                int d;
                switch (entry->align) {
                    case 0:
                        x = x_off + 16;
                        y = y_off + 19;
                        break;
                    case 2:
                        d = (w >> 1) - 160;
                        x = x_off - d;
                        goto set_y19;
                    case 1:
                    default:
                        d = w - 304;
                        x = x_off - d;
                    set_y19:
                        y = y_off + 19;
                        break;
                }
            }
            {
                unsigned int *ot4;
                set_rect(&box, x, y + 19, x + w - 1, y + 19);
                ot4 = ot + 4;
                add_rect_f4(ot4, box.words, (unsigned char)t);
                bright = t >> 1;
                bmp_font_select(3);
                font_set_code(2);
                bmp_font_set_color((bright & 0xff) | ((bright & 0xff) << 8) | ((bright & 0xff) << 16));
                draw_text_kerned((int)ot4, x, y - 5, (int)str, 0);
            }
        } else {
            bright = t >> 1;
            bmp_font_select(3);
            font_set_code(2);
            bmp_font_set_color((bright & 0xff) | ((bright & 0xff) << 8) | ((bright & 0xff) << 16));
            w = font_string_width_gtos(3, str);
            x = x_off + ((320 - w) >> 1);
            if (entry->align != 0) {
                if (entry->align == 3) {
                    y = y_off + 109;
                    centered = 1;
                    goto draw_sys_text;
                }
            } else {
                x = x_off + 16;
            }
            y = y_off + 17;
        draw_sys_text:
            {
                unsigned int *ot4 = ot + 4;
                bmp_font_draw_string((int)ot4, x, y, (int)str);
                DRAW_BAR(ot4, x, y + 24, x + w - 1, y + 24, (unsigned char)t);
            }
        }

        col = menu_palette_color(entry->u18, t);
        if (!centered) {
            DRAW_BAR(ot + 4, x_off, y_off, x_off + 319, y_off + 27, col);
        } else {
            unsigned int *ot4;
            int left_w;
            int rx;
            set_rect(&box, x_off, y + 13, x - 3, y + 14);
            ot4 = ot + 4;
            add_rect_f4(ot4, box.words, col);
            left_w = x - x_off;
            rx = left_w - 322;
            rx = x_off - rx;
            DRAW_BAR(ot4, rx, y + 13, rx + left_w - 3, y + 14, col);
        }

        call_draw_callback(entry->u0c, (int)(ot + 8), x_off, y_off, fb_y, t);

        if (flag == 0) {
            add_draw_area(ot + 16, fb_y << 11, fb_y << 10, ((fb_y + 207) << 10) | 0x13f);
            col = 0x00808080;
            if (mode == 0) {
                switch (ctx->u102 & 0xf) {
                    case 0:
                    case 1:
                    case 4:
                        break;
                    case 2:
                        add_sprt(ot, 0x00d00070, k_gtos_frontend_icon_table[4].uv, k_gtos_frontend_icon_table[4].wh, col);
                        break;
                    case 3:
                        add_sprt(ot, 0x00d00078, k_gtos_frontend_icon_table[4].uv, k_gtos_frontend_icon_table[4].wh, col);
                        break;
                }
                x = 192;
                y = ((ctx->u98[1] & 0xf0) == 0x20) ? 1 : 0;
                if (ctx->u102 & 0x10) {
                    x = 160;
                    y += 2;
                }
                {
                    IconInfo *ic = &k_gtos_frontend_icon_table[y];
                    add_sprt(ot, (x & 0xffff) | 0x00d00000, ic->uv, ic->wh, col);
                }
            }
            draw_box_ot(&box, ot, 0, 208, 319, 208, 0x00333333);
            add_draw_mode(ot, (unsigned short)(((signed char)(k_gtos_frontend_icon_table[0].tpage | 0x20)) | 0x200));
        }
        add_draw_area(ot + 4, fb_y << 11, fb_y << 10, ((fb_y + 239) << 10) | 0x13f);
    }
    add_draw_area(ot + 4090, fb_y << 11, fb_y << 10, ((fb_y + 239) << 10) | 0x13f);
#else
    MenuDrawRect box;
    int fb_y;
    HeaderEntry *entry;
    int centered;
    unsigned char flag;
    int t;
    unsigned int *ot;
    char *str;
    int w;
    int y;
    int x;
    unsigned int col;
    int bright;

    t = y_off;
    ot = ctx->ot + 1;
    fb_y = (g_gtmain_active_draw_buf_idx == 0) ? 240 : 0;
    flag = ctx->u112;
    if (y_off < 0) {
        t = -y_off;
    }
    if (t > 180) {
        t = 180;
    }
    t = ((180 - t) * 255) / 180;

    entry = ctx->entries[ctx->cur_idx];
    if (mode == 1) {
        entry = ctx->alt_entry;
    }
    str = entry->str;
    if (str != 0) {
        centered = 0;
        if (flag == 0) {
            unsigned char ch;
            w = font_text_width((unsigned char *)str);
            {
                int d;
                switch (entry->align) {
                    case 0:
                        x = x_off + 16;
                        y = y_off + 19;
                        break;
                    case 2:
                        d = (w >> 1) - 160;
                        x = x_off - d;
                        y = y_off + 19;
                        break;
                    case 1:
                    default:
                        d = w - 304;
                        x = x_off - d;
                        y = y_off + 19;
                        break;
                }
            }
            DRAW_LINE(ot + 4, x, y + 20, x + w - 1, y + 20, (unsigned char)t);
            bright = t >> 1;
            ch = (unsigned char)*str++;
            if (ch != 0) {
                unsigned int y_hi = y << 16;
                unsigned int glyphs = (unsigned int)k_gtmain_ui_font_glyphs;
                unsigned int rgb = ((bright & 0xff) | ((bright & 0xff) << 8) | ((bright & 0xff) << 16)) | 0x03000000;
                do {
                    unsigned int xy = (x & 0xffff) | y_hi;
                    struct FontGlyph *g = (struct FontGlyph *)(((unsigned int)ch << 3) + glyphs);
                    add_sprt(ot + 4, xy, g->uv | (g_gtmain_ui_font_clut_id << 16), g->wh, rgb);
                    ch = (unsigned char)*str++;
                    x += g->adv;
                } while (ch != 0);
            }
            add_draw_mode(ot + 4, 552);
        } else {
            bright = t >> 1;
            bmp_font_select(3);
            font_set_code(2);
            bmp_font_set_color((bright & 0xff) | ((bright & 0xff) << 8) | ((bright & 0xff) << 16));
            w = font_string_width_gtos(3, str);
            x = x_off + ((320 - w) >> 1);
            if (entry->align != 0) {
                if (entry->align == 3) {
                    y = y_off + 109;
                    centered = 1;
                    goto draw_sys_text;
                }
            } else {
                x = x_off + 16;
            }
            y = y_off + 17;
        draw_sys_text:
            bmp_font_draw_string((int)(ot + 4), x, y, (int)str);
            DRAW_LINE(ot + 4, x, y + 24, x + w - 1, y + 24, (unsigned char)t);
        }

        col = menu_palette_color(entry->u18, t);
        if (!centered) {
            DRAW_BAR(ot + 4, x_off, y_off, x_off + 319, y_off + 27, col);
        } else {
            int left_w;
            int rx;
            DRAW_BAR(ot + 4, x_off, y + 13, x - 3, y + 14, col);
            left_w = x - x_off;
            rx = left_w - 322;
            rx = x_off - rx;
            DRAW_BAR(ot + 4, rx, y + 13, rx + left_w - 3, y + 14, col);
        }

        call_draw_callback(entry->u0c, (int)(ot + 8), x_off, y_off, fb_y, t);

        if (flag == 0) {
            add_draw_area(ot + 16, fb_y << 11, fb_y << 10, ((fb_y + 207) << 10) | 0x13f);
            col = 0x00808080;
            if (mode == 0) {
                switch (ctx->u102 & 0xf) {
                    case 0:
                        x = 112;
                        y = 4;
                        break;
                    case 1:
                        x = 128;
                        y = 5;
                        break;
                    case 2:
                        x = 128;
                        y = 5;
                        add_sprt(ot, 0x00d00030, k_gtos_frontend_icon_table[6].uv, k_gtos_frontend_icon_table[6].wh, col);
                        break;
                    case 3:
                        x = 56;
                        y = 5;
                        add_sprt(ot, 0x00d00078, k_gtos_frontend_icon_table[6].uv, k_gtos_frontend_icon_table[6].wh, col);
                        break;
                    case 4:
                        y = -1;
                        break;
                }
                if (y >= 0) {
                    IconInfo *ic = &k_gtos_frontend_icon_table[y];
                    add_sprt(ot, (x & 0xffff) | 0x00d00000, ic->uv, ic->wh, col);
                }
                x = 192;
                y = ((ctx->u98[1] & 0xf0) == 0x20) ? 1 : 0;
                if (ctx->u102 & 0x10) {
                    x = 160;
                    y += 2;
                }
                {
                    IconInfo *ic = &k_gtos_frontend_icon_table[y];
                    add_sprt(ot, (x & 0xffff) | 0x00d00000, ic->uv, ic->wh, col);
                }
            }
            draw_box_ot(&box, ot, 0, 208, 319, 208, 0x00333333);
            add_draw_mode(ot, (unsigned short)(((signed char)(k_gtos_frontend_icon_table[0].tpage | 0x20)) | 0x200));
        }
        add_draw_area(ot + 4, fb_y << 11, fb_y << 10, ((fb_y + 239) << 10) | 0x13f);
    }
    add_draw_area(ot + 4090, fb_y << 11, fb_y << 10, ((fb_y + 239) << 10) | 0x13f);
#endif
}
