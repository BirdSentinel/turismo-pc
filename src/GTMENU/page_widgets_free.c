/* Frees the page's widgets, and each scroll list a widget owns, then empties the widget list. */
#include "page_widget.h"

extern PageWidgetList g_gtmenu_widget_list;
void scroll_list_free_gtmenu();
void heap_free(void *);
void page_widgets_reset(void);

void page_widgets_free(void)
{
    PageWidget *widget = g_gtmenu_widget_list.head;

    while (widget != 0) {
        ScrollList *list = widget->list;
        PageWidget *next = widget->next;
        if (list != 0 && list->type == 3) {
            scroll_list_free_gtmenu(list);
        }
        heap_free(widget);
        widget = next;
    }
    page_widgets_reset();
}
