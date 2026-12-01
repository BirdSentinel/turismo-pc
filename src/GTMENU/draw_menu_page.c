/* Draw the current menu page into the ordering table. */
#include "page_draw.h"
#include "menu_draw_area.h"

typedef struct {
    unsigned char lead_padding[72];
    int has_hit_rects;
    unsigned short font_w;
    unsigned short font_h;
    unsigned short font_dy;
    unsigned char after_font_metrics_padding[10];
    int font_attr;
    unsigned char tail_padding[132];
} MenuPageDocState;

extern MenuPageDocState g_gtmenu_page_doc_list;
void draw_page_nodes();

void draw_menu_page(int ot)
{
    unsigned short *pos = (unsigned short *)((char *)&g_gtmenu_page_doc_list + 4);

    pos[0] = pos[40];
    pos[1] = pos[42];
    draw_page_nodes(ot, *(int *)&g_gtmenu_page_doc_list);
    set_menu_draw_area((void *)ot);
}
