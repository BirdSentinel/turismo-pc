/* Give the page's first scroll list back the selected row saved when it was left. */
#include "scroll_list.h"

extern int g_gtmenu_scroll_list_primary;
extern short g_gtmenu_scroll_list_saved_sel;

void scroll_list_restore_selected(void)
{
    ((ScrollList *)g_gtmenu_scroll_list_primary)->sel = g_gtmenu_scroll_list_saved_sel;
}
