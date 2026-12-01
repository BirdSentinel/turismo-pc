/* Root screen setup for the full-height race menus. */

#include "race_menu_root.h"

int menu_call_callback();

void race_menu_set_root(char *menu, struct GTScreenDescriptor *screen)
{
    menu_call_callback(screen->init);
    menu[0x112] = 1;
    *(short *)(menu + 0x10a) = 0x140;
    *(short *)(menu + 0x10c) = 0xf0;
    *(short *)(menu + 0x10e) = 0x1b;
    menu[0x100] = 0;
    *(struct GTScreenDescriptor **)(menu + 0xc0) = screen;
    *(short *)(menu + 0x110) = 0xc;
}
