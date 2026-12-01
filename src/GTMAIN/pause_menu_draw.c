/* Pause menu and Ghost setting. */
#include "race_font.h"
#include "pause_menu.h"
#ifdef VERSION_US
extern struct MenuBox g_gtmain_pause_menu_box;
extern char g_gtmain_pause_active;
extern short g_gtmain_finish_phase;
extern int g_gtmain_ot_cur_prio1_overlay;
extern char g_gtmain_pause_selected_idx;
extern char g_gtmain_pause_item_count;
extern char g_gtmain_pause_blink_frame;
extern unsigned char *g_gtmain_pause_active_list_ptr;
extern char *g_gtmain_us_pause_label_table[8];
extern unsigned char g_gtmain_ghost_visibility_flag;
extern char g_gtmain_locale_text_bank_off_on[];
void font_set_face();
void font_set_tint();
int font_string_width();
int font_print_string();
int draw_rect_poly();
int add_tpage_prim();
int crt_sprintf_gtos_alias(char *, const char *, ...);

void draw_pause_menu(void)
{
    struct MenuBox *box;
    short bounds[4];
    char buf[256];
    int x;
    int y;
    int w;
    int h;
    int prim;
    int i;
    int count;
    int selected;
    char *str;
    char *setting_text;
    int item;
    int text_width;
    int color;
    int blink_frame;
    int blink;
    char *out;

    if (g_gtmain_pause_active == 0) {
        return;
    }
    if (g_gtmain_finish_phase != 0) {
        return;
    }
    /* kept: the plain form compiles differently; cause not established */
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
        blink = blink_frame & 1;
        item = g_gtmain_pause_active_list_ptr[i];
        str = g_gtmain_us_pause_label_table[item];
        color = 0x808080;
        /* kept: the plain form compiles differently; cause not established */
        out = buf;
        if (blink && i == selected) {
            color = 0x80;
        }
        font_set_tint(color);
        if (item == PAUSE_ITEM_GHOST) {
            setting_text = g_gtmain_locale_text_bank_off_on + 5;
            if (g_gtmain_ghost_visibility_flag) {
                setting_text = g_gtmain_locale_text_bank_off_on;
            }
            crt_sprintf_gtos_alias(out, "%s %s", str, setting_text);
            str = buf;
            font_string_width(RACE_FONT_8, str);
        }
        text_width = font_string_width(RACE_FONT_8, str);
        font_print_string(prim, x + ((w - text_width) >> 1), y, str);
        y += 10;
    }
}
#endif
