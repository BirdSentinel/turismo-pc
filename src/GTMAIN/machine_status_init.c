#include <sys/types.h>
#include <stdio.h>
extern char g_gtmain_setup_category_cursor[];
struct TuneCursorHeader;
extern struct TuneCursorHeader g_gtmain_change_parts_group_cursor;
extern int g_gtmain_tune_submenu_state;
void tune_icon_menu_reset();

int machine_status_init(void)
{
    printf((int)"machine status init\n");
    tune_icon_menu_reset((int)&g_gtmain_change_parts_group_cursor);
    tune_icon_menu_reset((int)g_gtmain_setup_category_cursor);
    *(char *)&g_gtmain_tune_submenu_state = 0;
    return 0;
}
