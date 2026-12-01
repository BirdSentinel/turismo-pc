/* Pointer hit test over the page's widgets: the first widget whose box holds the point becomes the hovered one. */
#include "page_widget.h"

extern PageWidgetList g_gtmenu_widget_list;
static void page_widget_set_active();
int point_in_rect();

int page_widgets_hit_test(int x, int y)
{
    int found;
    PageWidget *widget;
    int point[8];

    found = 0;
    widget = g_gtmenu_widget_list.head;
    y <<= 16;
    point[0] = (x & 0xffff) | y;
    if (widget != 0) {
        do {
            if (point_in_rect(widget, point) != 0) {
                page_widget_set_active(widget);
                found = 1;
            }
            widget = widget->next;
        } while (widget != 0 && found == 0);
    }
    if (found == 0) {
        page_widget_set_active(0);
    }
    return found;
}

extern int g_gtmenu_hovered_widget;

static void page_widget_set_active(int widget)
{
    g_gtmenu_hovered_widget = widget;
}
