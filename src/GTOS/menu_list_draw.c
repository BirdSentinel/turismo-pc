#include "menu_list.h"

struct Item;
struct ChoiceDraw {
    char current, previous;
    short x, y, prev_x, prev_y;
    unsigned char alpha, prev_alpha;
};
extern signed char blink_on;
int menu_palette_color(int, int);
void draw_arrow_up(int, int, int, int);
void draw_arrow_down(int, int, int, int);
int draw_arrow_right(int, int, int, int);
void draw_arrow_left(int, int, int, int);
void menu_list_draw_item();
void *add_draw_mode(unsigned int *, unsigned short);

void menu_list_draw(struct ChoiceDraw *out, int ot, struct MenuList *choice, int x, int y, int alpha, int flags)
{
    short prev_x, prev_y, cur_x, cur_y;
    int prev_alpha = 0;
    int color = menu_palette_color(0, alpha);
    int cur_alpha = alpha;

    prev_x = cur_x = x;
    prev_y = cur_y = y;
    out->previous = -1;
    if (choice->direction != 0) {
        out->previous = choice->previous;
        switch (choice->direction) {
        case 4: {
            short size = choice->height;
            char step = choice->timer;
            int dy = size * step;
            int fade = cur_alpha * (12 - step);
            prev_y = y - dy / 12;
            prev_alpha = fade / 12;
            cur_y = prev_y + size;
            break;
        }
        case 3: {
            short size = choice->height;
            char step = choice->timer;
            int dy = size * step;
            int fade = cur_alpha * (12 - step);
            prev_y = y + dy / 12;
            prev_alpha = fade / 12;
            cur_y = prev_y - size;
            break;
        }
        case 1: {
            short size = choice->width;
            char step = choice->timer;
            int dx = size * step;
            int fade = cur_alpha * (12 - step);
            prev_x = x + dx / 12;
            prev_alpha = fade / 12;
            cur_x = prev_x - size;
            break;
        }
        case 2: {
            short size = choice->width;
            char step = choice->timer;
            int dx = size * step;
            int fade = cur_alpha * (12 - step);
            prev_x = x - dx / 12;
            prev_alpha = fade / 12;
            cur_x = prev_x + size;
            break;
        }
        }
        menu_list_draw_item(ot, (struct Item *)(choice->items + choice->previous * 12), prev_x, prev_y, prev_alpha >> 1, 0);
        cur_alpha = choice->timer * 255 / 12;
    } else if (!(choice->flags & 0x20) && blink_on && (flags & 1)) {
        switch (choice->flags & 0x1f) {
        case 1:
            draw_arrow_up(ot, (short)x, (short)y - (choice->height >> 1) - 12, color);
            draw_arrow_down(ot, (short)x, (short)y + (choice->height >> 1) + 12, color);
            break;
        case 0:
            draw_arrow_left(ot, (short)x - (choice->width >> 1) - 12, (short)y, color);
            draw_arrow_right(ot, (short)x + (choice->width >> 1) + 12, (short)y, color);
            break;
        }
        add_draw_mode((unsigned int *)ot, 0x220);
    }
    menu_list_draw_item(ot, (struct Item *)(choice->items + choice->selected * 12), cur_x, cur_y, cur_alpha >> 1, 1);
    {
        char current = choice->selected;
        out->x = cur_x;
        out->y = cur_y;
        out->alpha = cur_alpha;
        out->prev_x = prev_x;
        out->prev_y = prev_y;
        out->prev_alpha = prev_alpha;
        out->current = current;
    }
}
