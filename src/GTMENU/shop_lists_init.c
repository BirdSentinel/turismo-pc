#include "item_list.h"

extern char g_gtmenu_car_list_primary[];
extern char g_gtmenu_car_list_secondary[];

void shop_lists_init(void)
{
    item_list_init((ItemList *)g_gtmenu_car_list_primary);
    item_list_init((ItemList *)g_gtmenu_car_list_secondary);
}
