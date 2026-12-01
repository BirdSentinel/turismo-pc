#include "player_pad.h"

int menu_step_cursor();
void menu_play_sfx_gtmain();

struct SetupItem {
    unsigned char flags;
    void *entry;
};

struct SetupPage {
    signed char count;
    signed char selected;
    unsigned char after_selected_padding[2];
    struct SetupItem *items;
    char *title, *col1, *col2;
    signed char select_count;
    unsigned char r, g, b;
};


int setup_page_select(struct SetupPage *page, PadState *pad)
{
    struct SetupItem *items;
    unsigned short buttons;
    int result;
    int cancel;

    items = page->items;
    page->selected = menu_step_cursor(pad->trig | pad->rep, page->selected, page->select_count, 0x10, 0x40, 0, 1);
    buttons = pad->trig;
    result = -1;
    if (buttons & 0x6000) {
        if (items[page->selected].flags & 0x20) {
            menu_play_sfx_gtmain(6);
            cancel = buttons & 0x9000;
        } else {
            result = page->selected;
            cancel = buttons & 0x9000;
        }
    } else {
        cancel = buttons & 0x9000;
    }
    if (cancel) {
        result = -2;
    }
    return result;
}
