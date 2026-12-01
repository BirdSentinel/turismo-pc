/* The GT HiFi quick menu. */
#include "menu.h"
extern char k_gtmain_qm_hifi_actions[];
#include "gt_screen_descriptor.h"
extern struct GTScreenDescriptor g_gtmain_qm_gt_hifi_screen;
int quick_menu_run();

int quick_menu_gt_hifi(int can_replay)
{
    return quick_menu_run((int)&g_gtmain_qm_gt_hifi_screen, can_replay, (int)&g_gtmain_qm_hifi_menu, (int)k_gtmain_qm_hifi_actions, 9);
}
