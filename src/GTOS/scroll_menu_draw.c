#include "scroll_menu.h"

typedef struct {
    short scroll_off;
    signed char idx[24];
    signed char alpha[24];
    short x[24];
    short y[24];
} MenuLayout;

typedef struct {
    char pad[8];
    unsigned short w;
} SprHeader;

typedef struct {
    short x0, y0, x1, y1;
} __attribute__((aligned(4))) MenuRect;

static __inline__ MenuRect menu_make_rect(short x0, short y0, short x1, short y1)
{
    MenuRect t = { x0, y0, x1, y1 };
    return t;
}

extern signed char blink_on;

#if !defined(VERSION_US) && !defined(VERSION_EU)
#ifndef GTMAIN_JP_CUP_LABELS
const char g_gtos_cup_pad[4] = "";
#include "gtos_cup_labels_jp.inc"
#endif
#endif
int menu_palette_color();
int pack_gray_rgb();
int menu_pulse_rgb();
int menu_pulse_channel();
int draw_sprite();
void draw_sprite_scaled();
void draw_arrow_up();
void draw_arrow_down();
void *add_draw_mode();
void *add_rect_f4();
void bmp_font_select();
void font_set_code();
void bmp_font_set_color();
int font_string_width_gtos();
int bmp_font_draw_string();

void scroll_menu_draw(int ot, void *m, int x, int y, int state, int bright, int record_layout, int layout)
{
    MenuRect rect;
    short draw_y;
    int start;
    int vis_or_scroll;
    int end;
    int cur;
    int prev_or_first;
    int extra_y;
    struct ScrollMenuItem *it;
    int step;
    int align;
    int no_hl;
    int fade_out_idx = 0;
    int fade_in_idx = 0;
    int count;
    int half;

    font_set_code(0);
    vis_or_scroll = ((struct ScrollMenu *)m)->rows;
    draw_y = y;
    half = vis_or_scroll / 2;
    cur = ((struct ScrollMenu *)m)->selected;
    step = ((struct ScrollMenu *)m)->item_height + ((struct ScrollMenu *)m)->item_gap;
    align = ((struct ScrollMenu *)m)->align_flags & 0x1f;
    no_hl = ((struct ScrollMenu *)m)->align_flags & 0x20;
    extra_y = ((struct ScrollMenu *)m)->extra_y;
    start = cur - half;
    if (start < 0) {
        start = 0;
    }
    if (start + vis_or_scroll > ((struct ScrollMenu *)m)->count) {
        start = ((struct ScrollMenu *)m)->count - vis_or_scroll;
    }
    end = start + vis_or_scroll;
    prev_or_first = ((struct ScrollMenu *)m)->previous - half;
    if (prev_or_first < 0) {
        prev_or_first = 0;
    }
    if (prev_or_first + vis_or_scroll > ((struct ScrollMenu *)m)->count) {
        prev_or_first = ((struct ScrollMenu *)m)->count - vis_or_scroll;
    }
    if (start != prev_or_first) {
        ((struct ScrollMenu *)m)->scroll_direction = (start > prev_or_first) ? 3 : 4;
        ((struct ScrollMenu *)m)->scroll_timer = 8;
    }
    vis_or_scroll = 0;
    if (((struct ScrollMenu *)m)->scroll_direction != 0) {
        if (--((struct ScrollMenu *)m)->scroll_timer <= 0) {
            ((struct ScrollMenu *)m)->scroll_direction = 0;
            ((struct ScrollMenu *)m)->scroll_timer = 0;
        } else {
            switch (((struct ScrollMenu *)m)->scroll_direction) {
            case 3:
                start--;
                vis_or_scroll = (step * (8 - ((struct ScrollMenu *)m)->scroll_timer)) / 8;
                draw_y -= vis_or_scroll;
                fade_out_idx = start;
                fade_in_idx = end - 1;
                break;
            case 4:
                end++;
                vis_or_scroll = (step * ((struct ScrollMenu *)m)->scroll_timer) / 8;
                draw_y -= vis_or_scroll;
                fade_in_idx = start;
                fade_out_idx = end - 1;
                break;
            }
            vis_or_scroll -= step;
        }
    }

    prev_or_first = start;
    count = 0;
    it = &((struct ScrollMenu *)m)->items[start];
    for (; start < end; it++, start++, count++) {
        int b;
        short draw_x;
        SprHeader *spr;

        if (record_layout) {
            ((MenuLayout *)layout)->idx[count] = start;
        }
        b = bright;
        if (it->flags & 0x40) {
            b >>= 1;
        }
        if (((struct ScrollMenu *)m)->scroll_direction != 0) {
            if (start == fade_out_idx) {
                b = (b * ((struct ScrollMenu *)m)->scroll_timer) / 8;
            } else if (start == fade_in_idx) {
                b -= (b * ((struct ScrollMenu *)m)->scroll_timer) / 8;
            }
        }
        switch (it->flags & 0x3f) {
        case 2:
        case 3:
        case 10:
        case 11:
            if ((start == cur) & (no_hl == 0)) {
                b = menu_pulse_channel(0, b);
            }
            break;
        default:
            if ((start == cur) & (no_hl == 0)) {
                bmp_font_set_color(menu_pulse_rgb(b >> 1));
            } else {
                bmp_font_set_color(pack_gray_rgb(b >> 1));
            }
            break;
        }

        draw_x = x;
        switch (it->flags & 0x3f) {
        case 9:
        case 11:
            draw_y += extra_y;
        case 8:
        case 10:
            draw_x = x;
            break;
        case 7:
            draw_y += extra_y;
        case 3:
            spr = (SprHeader *)it->data;
            switch (align) {
            case 0:
                draw_x = x - ((spr->w * it->param) >> 8);
                break;
            case 2:
                draw_x = x - ((spr->w * it->param) >> 7);
                break;
            }
            draw_sprite_scaled(it->data, ot + 4, draw_x, draw_y, b >> 1, it->param);
            break;
        case 6:
            draw_y += extra_y;
        case 2: {
            int off;
            spr = (SprHeader *)it->data;
            switch (align) {
            case 0:
                off = spr->w >> 1;
                goto set_x2;
            case 2:
                off = spr->w;
            set_x2:
                draw_x = x - off;
                break;
            }
            draw_sprite(spr, ot + 4, draw_x, draw_y, b >> 1);
            break;
        }
        case 14: {
            char *str = (char *)it->data;
            int w = font_string_width_gtos(2, str);
            MenuRect *rp;
            goto draw_bar;
        case 13:
            draw_y += extra_y;
        case 12:
            w = 320;
            str = (char *)it->data;
        draw_bar:
            rp = &rect;
            rect = menu_make_rect(draw_x, draw_y + 17, draw_x + w - 1, draw_y + 17);
            add_rect_f4(ot + 4, rp, menu_palette_color(it->param, b) | 0x02000000);
            rect = menu_make_rect(draw_x - 20, draw_y + 3, draw_x - 10, draw_y + 13);
            add_rect_f4(ot + 4, rp, menu_palette_color(it->param, b));
            bmp_font_select(2);
            switch (align) {
            case 0:
                draw_x = x - (font_string_width_gtos(2, str) >> 1);
                break;
            case 2:
                draw_x = x - font_string_width_gtos(2, str);
                break;
            }
            bmp_font_draw_string(ot + 4, draw_x, draw_y, str);
            break;
        }
        case 5:
            draw_y += extra_y;
        case 1: {
            char *str = (char *)it->data;
            bmp_font_select(2);
            switch (align) {
            case 0:
                draw_x = x - (font_string_width_gtos(2, str) >> 1);
                break;
            case 2:
                draw_x = x - font_string_width_gtos(2, str);
                break;
            }
            bmp_font_draw_string(ot + 4, draw_x, draw_y, str);
            break;
        }
        case 4:
            draw_y += extra_y;
        case 0:
        default: {
            char *str = (char *)it->data;
            bmp_font_select(3);
            switch (align) {
            case 0:
                draw_x = x - (font_string_width_gtos(3, str) >> 1);
                break;
            case 2:
                draw_x = x - font_string_width_gtos(3, str);
                break;
            }
            bmp_font_draw_string(ot + 4, draw_x, draw_y, str);
            break;
        }
        }

        if (record_layout) {
            ((MenuLayout *)layout)->alpha[count] = b >> 1;
            ((MenuLayout *)layout)->x[count] = draw_x;
            ((MenuLayout *)layout)->y[count] = draw_y;
        }
        draw_y += step;
    }

    if (blink_on != 0) {
        int col = menu_palette_color(0, bright);
        if (prev_or_first != 0) {
            draw_arrow_up(ot, x, y - 8, col);
        }
        if (end != ((struct ScrollMenu *)m)->count) {
            int dy = vis_or_scroll + 9;
            draw_arrow_down(ot, x, draw_y + dy, col);
        }
        add_draw_mode(ot, 0x220);
    }
    if (record_layout) {
        ((MenuLayout *)layout)->scroll_off = vis_or_scroll;
        ((MenuLayout *)layout)->idx[count] = -1;
    }
}
