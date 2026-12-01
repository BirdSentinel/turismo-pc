/* Aligns the page's text after an image by the last drawn image's flags. The page
   layout fields are reached from one base each, as the program reaches them. */
#include "page_node.h"

extern unsigned char g_gtmenu_page_last_drawn_nodes[];
extern unsigned char g_gtmenu_page_cursor_y[];
extern unsigned char g_gtmenu_page_line_margins[];

void apply_text_align(void)
{
    unsigned char *nodes;
    PageImage *image;

    nodes = g_gtmenu_page_last_drawn_nodes;
    __asm__("" : "=r"(nodes) : "0"(nodes));
    image = *(PageImage **)nodes;
    if ((image->flags & 0x20) != 0) {
        *(unsigned short *)(nodes - 106) += *(unsigned short *)(nodes + 42) - *(unsigned short *)(nodes - 34);
    } else if ((image->flags & 0x08) != 0) {
        unsigned char *cursor_y = g_gtmenu_page_cursor_y;
        __asm__("" : "=r"(cursor_y) : "0"(cursor_y));
        *(unsigned short *)cursor_y += (*(unsigned short *)(cursor_y + 148) >> 1) - *(unsigned short *)(cursor_y + 72);
    } else if ((image->flags & 0x80) != 0) {
        unsigned char *margins = g_gtmenu_page_line_margins;
        unsigned short v;
        __asm__("" : "=r"(margins) : "0"(margins));
        v = *(unsigned short *)(margins + 32);
        *(unsigned short *)(margins - 80) = v;
        *(unsigned short *)margins = v;
    }
}
