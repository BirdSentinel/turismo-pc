struct PageLinkRectCountNode {
    int pad;
    struct PageLinkRectCountNode *next;
};
extern struct PageLinkRectCountNode *g_gtmenu_page_link_rects;

static int count_page_link_rects(void)
{
    struct PageLinkRectCountNode *p = g_gtmenu_page_link_rects;
    int n = 0;

    while (p != 0) {
        p = p->next;
        n++;
    }
    return n;
}
