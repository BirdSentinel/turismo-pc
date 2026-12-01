#include "player_pad.h"

int menu_step_cursor();

typedef struct {
    char count;
    char before_cursor_padding[0xc];
    char cursor;
    char prev_cursor;
} MenuCursor;


int tune_icon_menu_input(MenuCursor *menu, PadState *pad)
{
    int result;
    char cursor;
    unsigned short buttons;

    result = -1;
    cursor = menu->cursor;
    menu->prev_cursor = cursor;
    buttons = pad->trig;
    if (buttons & 0x6000) {
        result = cursor;
    } else if (buttons & 0x9000) {
        result = -2;
    } else {
        buttons |= pad->rep;
        menu->cursor = menu_step_cursor(buttons, cursor, menu->count, 0x10, 0x40, 0, 0);
    }
    return result;
}
