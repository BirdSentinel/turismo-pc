/* Award screen for a new machine or bonus item. */

#include "machine_get.h"

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_congratulations[];
#else
extern char k_gtmain_str_congratulation[];
#endif
int menu_screen_noop(void);

struct GTScreenDescriptor machine_get_screen = {
    0x200,
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_str_congratulations,
#else
    k_gtmain_str_congratulation,
#endif
    machine_get_update,
    machine_get_draw,
    machine_get_init,
    menu_screen_noop,
    18,
};

void machine_get_setup(MachineGetState *state, int stop_music, struct GTScreenDescriptor *next_screen, int screen_mode_id, int bonus_item)
{
    MachineGetState **active_state;

    active_state = &machine_get_state;
    *active_state = state;
    state->stop_music = stop_music;
    (*active_state)->next_screen = next_screen;
    (*active_state)->bonus_item = bonus_item;
    machine_get_screen.banner_palette = screen_mode_id;
}
