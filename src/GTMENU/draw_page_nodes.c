/* Draws a page's node list into the ordering table, each node by its type. */
#include "page_node.h"

extern int g_gtmenu_nav_rects_built;
extern int *g_gtmenu_page_prev_drawn_node;
extern unsigned char g_gtmenu_page_last_drawn_nodes[];

int cursor_snap_nearest_rect();
int page_build_hit_rects(void);
void draw_page_text();
void apply_volume_noop_us();
void begin_page_anchor();
void draw_page_table();
void draw_page_box();
void apply_page_tag();

void draw_page_nodes(void *ot, PageNode **head)
{
    PageNode *cur;

    g_gtmenu_page_prev_drawn_node = 0;
    for (cur = *head; cur != 0; cur = cur->next) {
        switch (*cur->data.type) {
        case PAGE_NODE_TEXT:
            draw_page_text(ot, cur);
            *(int **)(g_gtmenu_page_last_drawn_nodes + 8) = cur->data.type;
            break;
        case PAGE_NODE_IMAGE:
            *(PageNode **)(g_gtmenu_page_last_drawn_nodes + 24) = cur;
            apply_volume_noop_us(ot, cur->data.image);
            *(int **)(g_gtmenu_page_last_drawn_nodes + 0) = cur->data.type;
            break;
        case 0x8003:
            begin_page_anchor(cur);
            break;
        case PAGE_NODE_TABLE:
            draw_page_table(ot, cur);
            *(int **)(g_gtmenu_page_last_drawn_nodes + 12) = cur->data.type;
            break;
        case PAGE_NODE_BOX:
            draw_page_box(ot, cur->data.box);
            break;
        default:
            apply_page_tag(cur->data.raw);
            *(int **)(g_gtmenu_page_last_drawn_nodes + 16) = cur->data.type;
            break;
        }
        g_gtmenu_page_prev_drawn_node = cur->data.type;
        __asm__ volatile ("" ::: "memory");
    }
    if (g_gtmenu_nav_rects_built == 0) {
        page_build_hit_rects();
        cursor_snap_nearest_rect(320, 240);
    }
}
