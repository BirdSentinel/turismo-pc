/* Draws the credits lines now on screen, each in its type's colour, the colours
   dimming as the ending fades out. */
#include "ot_layer.h"
#include "credits.h"

extern int g_gtend_credits_item_count;
extern CreditItem credit_items[];
extern int credits_first;
extern int credits_scroll;
extern int g_gtend_credits_color_titles;
extern int g_gtend_credits_color_heading;
extern int g_gtend_credits_color_person;
extern int credits_fade;
extern int g_gtend_credits_color_role;
extern int g_gtend_credits_color_subitem;
void font_select(int);
void font_set_color(unsigned int);
void font_draw_string();
#define RGB(r,g,b) (((r)&0xff) | (((g)&0xff)<<8) | (((b)&0xff)<<16))

void credits_draw_text(OtLayer *layer)
{
    unsigned long *ot = layer->ot;
    int v = 128 - credits_fade;
    int lo, hi;

    if (v < 0) {
        v = 0;
    }
    lo = (v * 48) / 128;
    hi = (v * 80) / 128;
    g_gtend_credits_color_titles = RGB(hi, hi, hi);
    g_gtend_credits_color_heading = RGB(hi, lo, lo);
    g_gtend_credits_color_person = RGB(hi, hi, hi);
    g_gtend_credits_color_role = RGB(lo, lo, hi);
    g_gtend_credits_color_subitem = RGB(hi, hi, hi);
    while (credit_items[credits_first].y < credits_scroll - 510) {
        credits_first++;
    }
    for (v = credits_first; v < g_gtend_credits_item_count; v++) {
        int y;
        font_select(credit_items[v].font);
        {
            int top = credits_scroll - 480;
            y = credit_items[v].y - top;
        }
        if (y >= 481) {
            break;
        }
        switch (credit_items[v].type) {
        case 0: font_set_color(g_gtend_credits_color_heading); break;
        case 1: font_set_color(g_gtend_credits_color_role); break;
        case 2: font_set_color(g_gtend_credits_color_person); break;
        case 3: font_set_color(g_gtend_credits_color_subitem); break;
        case 4:
        case 5:
        case 6:
        case 7:
            font_set_color(g_gtend_credits_color_titles);
            break;
        case 8:
        case 9:
            break;
        }
        {
            register unsigned long *a0 __asm__("$4") = ot;
            __asm__ volatile("" : "=r"(a0) : "0"(a0));
            font_draw_string(a0, credit_items[v].x, y, credit_items[v].str);
        }
    }
}
