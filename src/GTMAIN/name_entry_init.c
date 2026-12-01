#include "keyboard_input.h"
#include "result_menu.h"

/* Name-entry screen setup: an 11-character keyboard holding the last name
   entered for modes 3, 4, 5, 7 and 8, else a 3-character one. */
extern KbState name_entry_keyboard;
extern char g_gtmain_player_name_entry_buf[];

int name_entry_init(void)
{
    struct ResultMenu *menu = &RESULT_MENU;

    switch (menu->mode) {
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
        gtmain_keyboard_state_init(&name_entry_keyboard, 0xb, 0x80, menu->name);
        keyboard_set_text(&name_entry_keyboard, g_gtmain_player_name_entry_buf);
        break;
    default:
        gtmain_keyboard_state_init(&name_entry_keyboard, 3, 0, menu->name);
        break;
    }
    return 0;
}
