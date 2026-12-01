/* Menu list input: the pad moves the selection, skipping disabled items, and
   starts the slide; returns the item on confirm, -2 on cancel, -3 on a move, else -1. */
#include "menu_list.h"
#include "menu_input.h"

int play_sfx_sample();

typedef struct {
    unsigned char flags;
    char tail_padding[11];
} MenuItem;

int menu_list_update(struct MenuList *list, struct MenuInput *input)
{
    int layout = list->flags & 31;
    char selection = list->selected;
    MenuItem *items = (MenuItem *)list->items;
    int result = -1;
    unsigned short buttons;
    int prev, next;

    if (list->direction) {
        if (++list->timer >= 12) {
            list->direction = MENU_SLIDE_NONE;
            list->timer = 0;
        }
    } else {
        list->previous = selection;
        buttons = input->pressed;
        if (buttons & 0x6000) {
            result = selection;
        } else if (buttons & 0x9000) {
            result = -2;
        } else {
            buttons |= input->repeated;
            switch (layout) {
            case 1:
                prev = buttons & 0x10;
                next = buttons & 0x40;
                break;
            case 0:
            default:
                prev = buttons & 0x80;
                next = buttons & 0x20;
                break;
            }
            if ((prev != 0) & (next != 0))
                return result;
            else {
                if (prev) {
                    play_sfx_sample(1, 0x4000, 0x40, 0);
                    switch (layout) {
                    case 0:
                        list->direction = MENU_SLIDE_LEFT;
                        break;
                    case 1:
                        list->direction = MENU_SLIDE_UP;
                        break;
                    }
                    do {
                        selection--;
                        if (selection < 0)
                            selection = list->count - 1;
                    } while (items[selection].flags & 0x40);
                } else if (next) {
                    play_sfx_sample(1, 0x4000, 0x40, 0);
                    switch (layout) {
                    case 0:
                        list->direction = MENU_SLIDE_RIGHT;
                        list->timer = 0;
                        break;
                    case 1:
                        list->direction = MENU_SLIDE_DOWN;
                        list->timer = 0;
                        break;
                    }
                    do {
                        selection++;
                        if (selection >= list->count)
                            selection = 0;
                    } while (items[selection].flags & 0x40);
                }
                list->selected = selection;
                if (list->previous != selection)
                    result = -3;
            }
        }
    }
    return result;
}
