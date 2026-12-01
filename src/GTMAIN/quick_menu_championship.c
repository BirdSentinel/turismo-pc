#include "menu.h"

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_qm_championship_screen[];
#else
#include "gt_screen_descriptor.h"
extern struct GTScreenDescriptor g_gtmain_qm_championship_screen;
#endif
extern int g_gtmain_quick_menu_next_session_flag;
int quick_menu_run();

int quick_menu_championship(int can_replay, int has_next_session)
{
    *(char *)&g_gtmain_quick_menu_next_session_flag = has_next_session;
    return quick_menu_run((int)&g_gtmain_qm_championship_screen, can_replay, (int)&g_gtmain_qm_championship_menu, 0, 6);
}
