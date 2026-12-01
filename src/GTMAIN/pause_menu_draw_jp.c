#include "race_font.h"
#include "pause_menu.h"
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern struct MenuBox g_gtmain_pause_menu_box;
extern char g_gtmain_pause_active;
extern short g_gtmain_finish_phase;
extern int g_gtmain_ot_cur_prio1_overlay;
extern char g_gtmain_pause_selected_idx;
extern char g_gtmain_pause_item_count;
extern char g_gtmain_pause_blink_frame;
extern char **g_gtmain_pause_active_list_ptr;
void font_set_face();
void font_set_tint();
int font_string_width();
int font_print_string();
int draw_rect_poly();
int add_tpage_prim();

void draw_pause_menu(void)
{
    struct MenuBox *box;
    short bounds[4];
    int x;
    int y;
    int w;
    int h;
    int prim;
    int i;
    int count;
    int selected;
    char *str;
    int text_width;
    int color;
    int blink_frame;

    if (g_gtmain_pause_active == 0) {
        return;
    }
    if (g_gtmain_finish_phase != 0) {
        return;
    }
    __asm__("" : "=r"(box) : "0"(&g_gtmain_pause_menu_box));
    y = box->y;
    x = box->x;
    bounds[0] = x;
    bounds[1] = y;
    w = box->w;
    h = box->h;
    bounds[2] = x + w;
    bounds[3] = y + h;
    prim = add_tpage_prim(g_gtmain_ot_cur_prio1_overlay, 64);
    prim = draw_rect_poly(prim, bounds, 0x2606060);
    font_set_face(RACE_FONT_8);
    y += 3;
    blink_frame = g_gtmain_pause_blink_frame++;
    count = g_gtmain_pause_item_count;
    selected = g_gtmain_pause_selected_idx;
    for (i = 0; i < count; i++) {
        str = g_gtmain_pause_active_list_ptr[i] + 1;
        text_width = font_string_width(RACE_FONT_8, str);
        color = 0x808080;
        if ((blink_frame & 1) && i == selected) {
            color = 0x80;
        }
        font_set_tint(color);
        font_print_string(prim, x + ((w - text_width) >> 1), y, str);
        y += 10;
    }
    /* kept: the plain form compiles differently; cause not established */
    __asm__("" : : "r"(prim));
}
#endif
