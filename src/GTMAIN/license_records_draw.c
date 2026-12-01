/* The license records screen: the selected test's ranking beside its neighbour
 * as the panel slides, under the header list. */
#include "record_entry.h"

typedef struct PanelSlotLayout {
    char id[2];
    short x0;
    short y0;
    short x1;
    short y1;
    unsigned char alpha[2];
    char pad[4];
} PanelSlotLayout;

typedef struct PanelRect {
    short x0;
    short y0;
    short x1;
    short y1;
} __attribute__((aligned(4))) PanelRect;

#define MAKE_PANEL_RECT(x0_, y0_, x1_, y1_) ({ \
    PanelRect _r; \
    _r.x0 = (x0_); \
    _r.y0 = (y0_); \
    _r.x1 = (x1_); \
    _r.y1 = (y1_); \
    _r; \
})

#if defined(VERSION_US) || defined(VERSION_EU)
#define HEADER_Y_OFFSET 56
#else
#define HEADER_Y_OFFSET 65
#endif

extern char g_gtos_frontend_scroll_state[];
extern char g_gtmain_records_course_grid_state[];
extern RecordEntry (*g_gtmain_license_records_group_ptr)[LICENSE_TEST_RANKS];
int menu_palette_color_gtmain();
void draw_license_test_records();
void draw_vertical_gradient(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, unsigned char arg6, unsigned char arg7, unsigned char arg8, unsigned char arg9, unsigned char arg10, unsigned char arg11);
void scroll_menu_draw();
void menu_list_draw();
int draw_rect_poly();

int license_records_draw(int ot, int x, int y, int state, int alpha)
{
    PanelSlotLayout layout;
    int buf[38];
    PanelRect rect;
    int idx;

    menu_list_draw(&layout, ot, g_gtmain_records_course_grid_state, x + 160, y + HEADER_Y_OFFSET, alpha, 1);
    idx = layout.id[1];
    if (idx >= 0) {
        scroll_menu_draw(ot, g_gtos_frontend_scroll_state, layout.x1, y + 100, state, layout.alpha[1], 1, buf);
        draw_license_test_records(ot, layout.x1, y, layout.alpha[1], idx, buf, g_gtmain_license_records_group_ptr[idx]);
    }
    idx = layout.id[0];
    scroll_menu_draw(ot, g_gtos_frontend_scroll_state, layout.x0, y + 100, state, layout.alpha[0], 1, buf);
    draw_license_test_records(ot, layout.x0, y, layout.alpha[0], idx, buf, g_gtmain_license_records_group_ptr[idx]);
    rect = MAKE_PANEL_RECT(x, y + 48, x + 319, y + 81);
    draw_rect_poly(ot, &rect, menu_palette_color_gtmain(20, alpha >> 2));
    draw_vertical_gradient(ot + 0x3e80, x, y, 320, 240, alpha, 0, 32, 64, 32, 16, 16);
    return 0;
}
