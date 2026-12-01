#include "menu.h"
extern char k_gtmain_qm_single_race_actions[];
#include "gt_screen_descriptor.h"
extern struct GTScreenDescriptor g_gtmain_qm_single_race_screen;
int quick_menu_run();

int quick_menu_single_race(int can_replay)
{
    return quick_menu_run((int)&g_gtmain_qm_single_race_screen, can_replay, (int)&g_gtmain_qm_single_race_menu, (int)k_gtmain_qm_single_race_actions, 3);
}
