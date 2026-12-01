struct MenuWidgetListNode {
    int pad[4];
    struct MenuWidgetListNode *next;
};
extern struct MenuWidgetListNode *g_gtmenu_widget_list;

static int page_widgets_count(void)
{
    struct MenuWidgetListNode *p = g_gtmenu_widget_list;
    int n = 0;

    while (p != 0) {
        p = p->next;
        n++;
    }
    return n;
}
