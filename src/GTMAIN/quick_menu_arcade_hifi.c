/* The Arcade HiFi quick menu. */
#include "menu.h"
extern char k_gtmain_qm_hifi_actions[];
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_qm_arcade_hifi_screen[];
#else
#include "gt_screen_descriptor.h"
extern struct GTScreenDescriptor g_gtmain_qm_arcade_hifi_screen;
#endif
int quick_menu_run();

int quick_menu_arcade_hifi(int can_replay)
{
    return quick_menu_run((int)&g_gtmain_qm_arcade_hifi_screen, can_replay, (int)&g_gtmain_qm_hifi_menu, (int)k_gtmain_qm_hifi_actions, 8);
}
