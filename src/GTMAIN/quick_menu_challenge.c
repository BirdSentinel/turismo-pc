#include "menu.h"
extern char k_gtmain_qm_challenge_actions[];
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_qm_challenge_screen[];
#else
#include "gt_screen_descriptor.h"
extern struct GTScreenDescriptor g_gtmain_qm_challenge_screen;
#endif
extern int g_gtmain_qm_challenge_title_ptr;
extern int g_gtmain_challenge_records_title_ptr;
int quick_menu_run();

int quick_menu_challenge(int can_replay, int kind, int title, int records_title)
{
    g_gtmain_qm_challenge_title_ptr = title;
    g_gtmain_challenge_records_title_ptr = records_title;
    return quick_menu_run((int)&g_gtmain_qm_challenge_screen, can_replay, (int)&g_gtmain_qm_challenge_menu, (int)k_gtmain_qm_challenge_actions, kind);
}
