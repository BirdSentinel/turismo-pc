struct MenuBoundingRect {
    short x;
    short y;
    short w;
    short h;
} __attribute__((aligned(4)));
struct Item {
    struct Item *next;
    char pad[32];
    unsigned int type;
    unsigned short x, y, w, h;
};
struct Group {
    struct Group *next;
    unsigned short x, y;
    char pad[32];
    struct Item *items;
};
struct RectList {
    int count;
    struct MenuBoundingRect rect[1];
};
struct CursorRectListBuf;
extern int g_gtmenu_link_group_list;
extern int g_gtmenu_nav_rects_built;
int page_widget_rect_count_eu(void);
int page_widget_fill_rects();
void set_cursor_rect_list(struct CursorRectListBuf *arg0);
int get_default_cursor_rect_list_eu(void);
int count_link_areas(void);
struct MenuBoundingRect circle_to_bounding_rect(int pt, int r);

int page_build_hit_rects(void)
{
    struct RectList *list;
    int base, first;
    int i;
    struct Group *g;
    struct Item *it;
    struct MenuBoundingRect c;

    list = (struct RectList *)get_default_cursor_rect_list_eu();
    base = page_widget_rect_count_eu();
    list->count = count_link_areas() + base;
    page_widget_fill_rects(list->rect, 0);
    i = 0;
    g = (struct Group *)g_gtmenu_link_group_list;
    first = base;
    while (g != 0) {
        it = g->items;
        while (it != 0) {
            switch (it->type) {
            case 1:
                list->rect[first + i].x = g->x + it->x;
                list->rect[first + i].y = g->y + it->y;
                list->rect[first + i].w = g->x + it->w - list->rect[first + i].x;
                list->rect[first + i].h = g->y + it->h - list->rect[first + i].y;
                break;
            case 2: {
                union { struct { short x, y; } p; int word; } pt;
                pt.p.x = it->w;
                pt.p.y = it->h;
                c = circle_to_bounding_rect(pt.word, it->x);
                list->rect[first + i].x = g->x + c.x;
                list->rect[first + i].y = g->y + c.y;
                list->rect[first + i].w = c.w;
                list->rect[first + i].h = c.h;
                break;
            }
            case 3:
                break;
            }
            it = it->next;
            i++;
        }
        g = g->next;
    }
    g_gtmenu_nav_rects_built = 1;
    set_cursor_rect_list(0);
    return 1;
}
