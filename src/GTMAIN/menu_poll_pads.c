/* Menu runner: reads both pads into the running menu's pad states. */
#include "menu_context.h"

extern int g_gtmain_menu_runner_ptr;
unsigned char *pad_raw_buffer();
void player_pad_update_gtmain();
int pad_update();

int menu_poll_pads(void)
{
    struct MenuContext *menu;
    unsigned char *raw;

    menu = (struct MenuContext *)g_gtmain_menu_runner_ptr;
    pad_update();
    raw = pad_raw_buffer(0);
    player_pad_update_gtmain(&menu->pad[0], raw);
    menu->pad_raw[0] = pad_raw_buffer(0);
    raw = pad_raw_buffer(4);
    player_pad_update_gtmain(&menu->pad[1], raw);
    menu->pad_raw[1] = pad_raw_buffer(4);
    return 1;
}
