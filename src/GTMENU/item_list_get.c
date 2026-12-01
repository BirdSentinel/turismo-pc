/* A car list's node by position: copied to g_gtmenu_car_list_item_copy, which is returned (0 when the list is shorter). */
#include "item_list.h"
#include "car_list.h"

extern char g_gtmenu_car_list_item_copy[];
int crt_memcpy();

int item_list_get_node(ItemList *list, int index)
{
    ItemNode *node;
    int i;

    for (node = list->head, i = 0; node != 0; node = node->next, i++) {
        if (i == index) {
            crt_memcpy(g_gtmenu_car_list_item_copy, node, sizeof(CarListItem));
            return (int)g_gtmenu_car_list_item_copy;
        }
    }
    return 0;
}
