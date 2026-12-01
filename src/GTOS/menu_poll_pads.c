/* Menu input: reads the pads once a frame into the running menu's two pad states. */
#include "menu_context.h"

extern struct MenuContext *g_gtos_active_menu_ctx;
unsigned char *pad_raw_buffer(unsigned int);
void player_pad_update();
int gtos_pad_update(void);

int menu_poll_pads(void)
{
    struct MenuContext *menu = g_gtos_active_menu_ctx;

    gtos_pad_update();
    player_pad_update(&menu->pad[0], pad_raw_buffer(0));
    menu->pad_raw[0] = pad_raw_buffer(0);
    player_pad_update(&menu->pad[1], pad_raw_buffer(4));
    menu->pad_raw[1] = pad_raw_buffer(4);
    return 1;
}
