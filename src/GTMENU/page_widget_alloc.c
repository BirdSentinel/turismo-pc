/* A new page widget of the given type over a box; its scroll list and link start empty. */
#include "page_widget.h"

/* A widget's box as the caller passes it: two words, x and y then w and h, low halfword first. */
typedef struct {
    int xy;
    int wh;
} PageWidgetBox;

void *heap_alloc(int);

PageWidget *page_widget_alloc(int type, PageWidgetBox *box)
{
    PageWidget *widget = heap_alloc(sizeof(PageWidget));

    /* kept: copying a halfword-aligned RECT gives four halfword moves, not these two words */
    *(PageWidgetBox *)&widget->x = *box;
    widget->list = 0;
    widget->type = type;
    widget->next = 0;
    return widget;
}
