struct PageLinkRectNode {
    int pad;
    struct PageLinkRectNode *next;
};
struct PageLinkRectList {
    struct PageLinkRectNode *head;
    struct PageLinkRectNode *tail;
};
extern struct PageLinkRectList g_gtmenu_page_link_rects;

void append_page_link_rect(struct PageLinkRectNode *node)
{
    if (g_gtmenu_page_link_rects.tail != 0) {
        g_gtmenu_page_link_rects.tail->next = node;
        g_gtmenu_page_link_rects.tail = node;
    } else {
        struct PageLinkRectList *l = &g_gtmenu_page_link_rects;
        __asm__("" : "=r"(l) : "0"(l));
        l->tail = node;
        l->head = node;
    }
}
