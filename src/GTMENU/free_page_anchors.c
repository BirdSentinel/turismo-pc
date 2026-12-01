struct PageAnchorNode {
    int pad;
    struct PageAnchorNode *next;
};
struct PageAnchorList {
    struct PageAnchorNode *head;
    struct PageAnchorNode *tail;
};
extern struct PageAnchorList g_gtmenu_page_link_rects;
void heap_free(void *);

void free_page_anchors(void)
{
    struct PageAnchorNode *p = g_gtmenu_page_link_rects.head;
    struct PageAnchorNode *next;
    struct PageAnchorList *l;

    while (p != 0) {
        next = p->next;
        heap_free(p);
        p = next;
    }
    l = &g_gtmenu_page_link_rects;
    __asm__("" : "=r"(l) : "0"(l));
    l->tail = 0;
    l->head = 0;
}
