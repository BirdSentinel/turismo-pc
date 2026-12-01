typedef struct {
    signed char sel_spr;
    signed char unsel_spr;
    signed char width;
} TuneIconMenuItem;

typedef struct {
    unsigned char f0;
    unsigned char f1;
    unsigned char after_tpage_padding[6];
    int w8;
    int wc;
} TuneIconSpriteInfo;

typedef struct {
    signed char count;
    signed char visible;
    signed char header_align_padding[2];
    TuneIconMenuItem *items;
    TuneIconSpriteInfo *sprites;
    signed char step_y;
    signed char cursor;
    signed char prev_cursor;
    signed char anim_dir;
    signed char anim_timer;
} TuneIconScrollMenu;

extern char blink_on;
int menu_palette_color_gtmain(int, int);
int menu_pulse_channel_gtmain(int, int);
void draw_arrow_up_gtmain(int, int, int, int);
void draw_arrow_down_gtmain(int, int, int, int);
void *add_tpage_prim(unsigned int *ot, unsigned short arg1);
void *add_sprite_prim();

void tune_icon_menu_draw(int ot, TuneIconScrollMenu *menu, int center_x, int top_y, int screen_state, int intensity, int focused)
{
    TuneIconSpriteInfo *sprites;
    int step_y;
    int cursor;
    int y;
    int col;
    int vis;
    int start;
    int end;
    int fade_in;
    int fade_out;
    int timer;
    int i;
    TuneIconMenuItem *item;
    TuneIconSpriteInfo *sp;
    int shade;
    int spr_idx;

    y = top_y;
    cursor = menu->cursor;
    step_y = menu->step_y;
    col = menu_palette_color_gtmain(2, intensity * blink_on);
    if (cursor != 0) {
        __asm__ ("" : "=r"(y) : "0"(y)); /* kept: the plain form compiles differently; cause not established */
        if (focused & 1) {
            draw_arrow_up_gtmain(ot, center_x, top_y - 8, col);
        }
    }
    start = menu->count - cursor;
    vis = menu->visible;
    if (start <= vis) {
        vis = start;
    } else if (focused != 0) {
        draw_arrow_down_gtmain(ot, center_x, top_y + step_y * vis + 8, col);
    }
    start = cursor;
    add_tpage_prim((unsigned int *)ot, 0x220);
    end = cursor + vis;
    shade = menu->prev_cursor;
    if (cursor != shade) {
        if (shade < cursor) {
            menu->anim_dir = 3;
        } else {
            menu->anim_dir = 4;
        }
        menu->anim_timer = 8;
    }
    fade_in = -1;
    fade_out = -1;
    if (menu->anim_dir != 0) {
        menu->anim_timer--;
        timer = menu->anim_timer;
        if (timer <= 0) {
            menu->anim_dir = 0;
            menu->anim_timer = 0;
        } else {
            switch (menu->anim_dir) {
            case 3:
                y -= (step_y * (8 - timer)) / 8;
                start--;
                fade_in = start;
                fade_out = start + menu->visible;
                break;
            case 4:
                y -= (step_y * timer) / 8;
                end++;
                if (end > menu->count) {
                    end = menu->count;
                }
                fade_out = start;
                fade_in = start + menu->visible;
                break;
            }
        }
    }
    item = &menu->items[start];
    sprites = menu->sprites;
    for (i = start; i < end; item++, i++) {
        shade = intensity >> 1;
        if (menu->anim_dir != 0) {
            if (i == fade_in) {
                shade = menu->anim_timer << 4;
            } else if (i == fade_out) {
                shade = 128 - (menu->anim_timer << 4);
            }
        }
        if (i == cursor) {
            vis = shade;
            if (focused != 0) {
                vis = menu_pulse_channel_gtmain(0, shade);
            }
            col = (vis & 0xff) | ((vis & 0xff) << 8) | ((vis & 0xff) << 16) | 0x01000000;
            spr_idx = item->sel_spr;
        } else {
            spr_idx = item->unsel_spr;
            col = (shade & 0xff) | ((shade & 0xff) << 8) | ((shade & 0xff) << 16) | 0x01000000;
        }
        sp = (TuneIconSpriteInfo *)((spr_idx * (int)sizeof(TuneIconSpriteInfo)) + (int)sprites);
        add_sprite_prim(ot, ((center_x - (item->width >> 1)) & 0xffff) | (y << 16),
                      sp->wc, sp->w8, col);
        add_tpage_prim((unsigned int *)ot, (signed char)(sp->f1 | 0x20) | 0x200);
        y += step_y;
    }
}
