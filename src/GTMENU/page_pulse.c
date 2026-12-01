#include "menu_overlays.h"

typedef union MenuRect {
    struct {
        short x0;
        short y0;
        short x1;
        short y1;
    } s;
    int words[2];
} MenuRect;

extern unsigned short g_gtmenu_cur_page_id;
extern unsigned short g_gtmenu_cur_page_sub_id;
void pulse_box();

void draw_menu_page_pulse(int ot)
{
#ifdef VERSION_EU
    MenuRect short_rect = ({ MenuRect r; r.s.x0 = 546; r.s.y0 = 58 + 16; r.s.x1 = 615; r.s.y1 = 93 + 16; r; });
    MenuRect tall_rect = ({ MenuRect r; r.s.x0 = 546; r.s.y0 = 58 + 16; r.s.x1 = 615; r.s.y1 = 129 + 16; r; });
#else
    MenuRect short_rect = ({ MenuRect r; r.s.x0 = 546; r.s.y0 = 58; r.s.x1 = 615; r.s.y1 = 93; r; });
    MenuRect tall_rect = ({ MenuRect r; r.s.x0 = 546; r.s.y0 = 58; r.s.x1 = 615; r.s.y1 = 129; r; });
#endif
    int page_id = g_gtmenu_cur_page_id;

    if (g_gtmenu_cur_page_sub_id == 50 || g_gtmenu_cur_page_sub_id == 51 || page_id == 18) {
        pulse_box(ot, &short_rect, 0);
    }
    if (page_id == 19) {
        pulse_box(ot, &tall_rect, 0);
    }
}
