/* Find the menu page's link under a point: rect links first, then each link
   area group's areas. Returns the link's href, or null. */
#include "link_area.h"
typedef struct {
    short x, y, w, h;
} Rect;
struct LinkRect {
    int before_next_padding;
    struct LinkRect *next;
    char href[32];
    Rect rect;
};
extern struct LinkRect *g_gtmenu_page_link_rects;
extern struct LinkAreaGroup *g_gtmenu_link_group_list;
int rect_contains_point(Rect, short, short);

void *page_link_hit_test(int x, int y)
{
    struct LinkRect *link = g_gtmenu_page_link_rects;
    struct LinkAreaGroup *group;
    struct LinkArea *found;

    while (link != 0) {
        if (rect_contains_point(link->rect, (short)x, (short)y) != 0) {
            break;
        }
        link = link->next;
    }
    if (link != 0) {
        return link->href;
    }
    group = g_gtmenu_link_group_list;
    found = 0;
    while (group != 0 && found == 0) {
        struct LinkArea *area = group->head;
        while (area != 0 && found == 0) {
            if (link_area_hit(area, group->origin, (short)x, (short)y) != 0) {
                found = area;
            }
            area = area->next;
        }
        group = group->next;
    }
    if (found != 0) {
        return found->href;
    }
    return 0;
}
