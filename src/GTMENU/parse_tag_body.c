#include "page_background.h"
#include "read_u24.h"

extern int g_gtmenu_page_link_color;
extern int g_gtmenu_page_alink_color;
extern int g_gtmenu_page_vlink_color;
extern int g_gtmenu_page_body_text_color;
extern int g_gtmenu_page_cur_text_color;
extern int g_gtmenu_page_bg_color;
char *read_page_string(char *, char *, int *);

char *parse_tag_body(int a0, char *a1)
{
    char buf[64];
    int len;
    int need_bg = 1;
    unsigned char flags;

    if ((*a1++ & 0x80) != 0) {
        return a1;
    }
    flags = *a1++;
    if ((flags & 1) != 0) {
        a1 = (char *)read_u24_le((unsigned char *)a1, &g_gtmenu_page_alink_color);
    }
    if ((flags & 2) != 0) {
        a1 = read_page_string(a1, buf, &len);
        set_page_background_image(a0, buf);
        need_bg = 0;
    }
    if ((flags & 4) != 0) {
        a1 = (char *)read_u24_le((unsigned char *)a1, &g_gtmenu_page_bg_color);
    }
    if ((flags & 8) != 0) {
        a1 = (char *)read_u24_le((unsigned char *)a1, &g_gtmenu_page_link_color);
    }
    if ((flags & 16) != 0) {
        int *p;
        a1 = (char *)read_u24_le((unsigned char *)a1, &g_gtmenu_page_body_text_color);
        p = &g_gtmenu_page_cur_text_color;
        __asm__("" : "=r"(p) : "0"(p));
        p[0] = p[-1];
    }
    if ((flags & 32) != 0) {
        a1 = (char *)read_u24_le((unsigned char *)a1, &g_gtmenu_page_vlink_color);
    }
    if (need_bg != 0) {
        set_page_background_color(g_gtmenu_page_bg_color);
    }
    return a1;
}
