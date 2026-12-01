struct PageLinkRectBounds {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
};
struct PageLinkRectEntry {
    int f0;
    int f4;
    char name[32];
    struct PageLinkRectBounds r;
};
struct PageLinkSource {
    char *base;
};
struct PageLinkRectEntry *alloc_page_link_rect(void);
void crt_strcpy(char *, char *);
void append_page_link_rect(struct PageLinkRectEntry *);

void add_page_link_rect(struct PageLinkRectBounds r, struct PageLinkSource *link_src)
{
    struct PageLinkRectEntry *n;

    r.y--;
    n = alloc_page_link_rect();
    n->r = r;
    crt_strcpy(n->name, link_src->base + 12);
    n->f4 = 0;
    append_page_link_rect(n);
}
