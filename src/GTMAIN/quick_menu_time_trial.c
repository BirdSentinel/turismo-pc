#include "menu.h"
extern char k_gtmain_qm_time_attack_actions[];
#include "gt_screen_descriptor.h"
extern struct GTScreenDescriptor g_gtmain_qm_time_trial_screen;
int quick_menu_run();

int quick_menu_time_trial(int can_replay)
{
    return quick_menu_run((int)&g_gtmain_qm_time_trial_screen, can_replay, (int)&g_gtmain_qm_time_attack_menu, (int)k_gtmain_qm_time_attack_actions, 7);
}
