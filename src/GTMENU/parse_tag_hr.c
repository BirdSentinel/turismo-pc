/* Parses an HR tag into a page box. Its flag byte: 1 sets box flag 0x1000000, 8 a height follows,
   2 a width follows, 4 a width in percent of the line follows. */
#include "page_node.h"

extern short g_gtmenu_page_hr_default_height;
extern unsigned char g_gtmenu_page_line_margins[];
int read_s16_le();

char *parse_tag_hr(int doc, unsigned char *p)
{
    int flags = 0;
    short left = ((short *)g_gtmenu_page_line_margins)[0];
    short right = ((short *)g_gtmenu_page_line_margins)[1];
    short w = right - left;
    short h = g_gtmenu_page_hr_default_height;
    unsigned char mask;

    p++;
    mask = *p++;
    if (mask & 1) {
        flags |= 0x1000000;
    }
    if (mask & 8) {
        p = (unsigned char *)read_s16_le(p, &h);
    }
    if (mask & 2) {
        p = (unsigned char *)read_s16_le(p, &w);
    } else if (mask & 4) {
        p = (unsigned char *)read_s16_le(p, &w);
        if (right - left > w) {
            w = (right - left) / 100 * w;
        } else {
            w = (short)(w / 100) * (right - left);
        }
    }
    append_page_box(doc, flags, h, w);
    return (char *)p;
}
