#include "transmission_box.h"

#if defined(VERSION_US) || defined(VERSION_EU)
char g_gtmain_default_steer_axis_cal[4] = { (char)128, 37, 120, 0 };
char g_gtmain_default_pedal_axis_cal[4] = { 0, (char)255, 0, 0 };
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
unsigned char g_gtmain_license_ui_phase = 0;
#else
extern unsigned char g_gtmain_license_ui_phase;
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
signed char license_scroll_reverse = 0;
signed char license_scroll_repeat = 0;
asm("\t.globl g_gtmain_license_ui_choice\ng_gtmain_license_ui_choice = license_scroll_reverse\n"
    "\t.globl g_gtmain_license_ui_choice_count\ng_gtmain_license_ui_choice_count = license_scroll_repeat\n");
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
signed char g_gtmain_license_desc_scroll_row = 0;
#else
extern signed char g_gtmain_license_desc_scroll_row;
#endif
extern signed char g_gtmain_license_desc_scroll_subpx;
extern signed char g_gtmain_license_desc_scroll_vel;

#if defined(VERSION_US) || defined(VERSION_EU)
#define SCROLL_STEP 12
#else
#define SCROLL_STEP 18
#endif

extern signed char g_gtmain_license_ui_choice;
extern short g_gtmain_license_at_btn_rect[4], g_gtmain_license_mt_btn_rect[4];

void init_glyph_cache(void);
int license_cursor_colour(int);
void draw_description_panel(int, int);
void shade_description_panel(int);
void draw_license_title(int);
void draw_license_examination(int);
int draw_license_header_bars(int);
void font_set_mode(int);

void draw_license_briefing_screen(int ot, int at_label, int mt_label, int desc_text)
{
    int left;
    int right;
    int swap_color;

#if !defined(VERSION_US) && !defined(VERSION_EU)
    init_glyph_cache();
#endif
    left = license_cursor_colour(0);
    right = 0;
    if (g_gtmain_license_ui_choice != 0) {
        swap_color = left;
        left = right;
        right = swap_color;
    }
    draw_transmission_box((unsigned int *)ot, left, (const char *)at_label, g_gtmain_license_at_btn_rect, 64);
    draw_transmission_box((unsigned int *)ot, right, (const char *)mt_label, g_gtmain_license_mt_btn_rect, 160);
    draw_description_panel(ot, desc_text);
    shade_description_panel(ot);
    font_set_mode(2);
    draw_license_title(ot);
    draw_license_examination(ot);
    font_set_mode(0);
    draw_license_header_bars(ot);
}

void update_license_scroll(void)
{
    int vel = g_gtmain_license_desc_scroll_vel;
    int pos = g_gtmain_license_desc_scroll_subpx;
    int n = g_gtmain_license_desc_scroll_row;

    pos += vel;
    if (pos >= SCROLL_STEP) {
        pos = 0;
        vel = 0;
        n++;
    }
    if (pos <= -SCROLL_STEP) {
        pos = 0;
        vel = 0;
        n--;
    }
    g_gtmain_license_desc_scroll_vel = vel;
    g_gtmain_license_desc_scroll_subpx = pos;
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_license_desc_scroll_row = n;
#else
    /* GNU as can move the explicit low-half store into the return slot. */
    __asm__ volatile("lui $1, %%hi(g_gtmain_license_desc_scroll_row)
	"
                     "sb %1, %%lo(g_gtmain_license_desc_scroll_row)($1)"
                     : "=m"(g_gtmain_license_desc_scroll_row) : "r"(n));
#endif
}

void tick_license_cursor_blink(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_license_ui_phase++;
#else
    int counter = g_gtmain_license_ui_phase + 1;

    __asm__ volatile("lui $1, %%hi(g_gtmain_license_ui_phase)
	"
                     "sb %1, %%lo(g_gtmain_license_ui_phase)($1)"
                     : "=m"(g_gtmain_license_ui_phase) : "r"(counter));
#endif
}
