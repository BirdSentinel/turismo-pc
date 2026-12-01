#include "menu.h"
extern char k_gtmain_qm_start_actions[];
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_qm_time_attack_start_screen[];
#else
#include "gt_screen_descriptor.h"
extern struct GTScreenDescriptor g_gtmain_qm_time_attack_start_screen;
#endif
int quick_menu_run();

int quick_menu_time_attack_start(void)
{
    return quick_menu_run((int)&g_gtmain_qm_time_attack_start_screen, 0, (int)&g_gtmain_qm_start_menu, (int)k_gtmain_qm_start_actions, 4);
}
