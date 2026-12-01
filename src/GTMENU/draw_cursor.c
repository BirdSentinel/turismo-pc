#include "psx_hw.h"

static short saved_x[2] = {0, 0};
static short saved_y[2] = {0, 0};
extern unsigned short g_gtmenu_cur_page_id;
extern int g_gtmenu_bg_redraw_flag;
struct CursorState {
    char lead_padding[24];
    unsigned char bg_saved;
    unsigned char draw_active;
};
extern struct CursorState g_gtmenu_cursor_render_state;
void page_widgets_draw(int);
int scroll_list_is_active_gtmenu(void);
void draw_pulsing_sprite(int, int, int);
void draw_background_tiles(int, short);
void cursor_save_bg();
void cursor_restore_bg();

void draw_cursor(int ot, short x, short y, int save_bg, int by_field)
{
    int field;
    struct CursorState *st = &g_gtmenu_cursor_render_state;
    if (by_field != 0) {
        field = ((*(volatile unsigned int *)GPU_STATUS_ADDR) >> 31) ^ 1;
    } else {
        field = -1;
    }
    if (st->draw_active == 0 && save_bg != 0) {
        cursor_save_bg(ot, x, y, field);
        saved_x[0] = saved_x[1] = x;
        saved_y[0] = saved_y[1] = y;
    } else {
        if (st->bg_saved != 0) {
            if (g_gtmenu_cur_page_id != 0x28f && g_gtmenu_cur_page_id != 0x293 && scroll_list_is_active_gtmenu() == 0) {
                if (g_gtmenu_cur_page_id != 0x2e && g_gtmenu_cur_page_id != 4 && g_gtmenu_cur_page_id != 5 && g_gtmenu_cur_page_id != 6) {
                    draw_pulsing_sprite(ot, x, y);
                }
            }
        }
        if (save_bg != 0) {
            cursor_save_bg(ot, x, y, field);
        }
        page_widgets_draw(ot);
        if (*(char *)&g_gtmenu_bg_redraw_flag != 0) {
#ifdef VERSION_EU
            draw_background_tiles(0, 16);
#else
            draw_background_tiles(0, 0);
#endif
        }
        if (st->bg_saved != 0 && save_bg != 0) {
            if (field < 0) {
                cursor_restore_bg(ot, saved_x[0], saved_y[0], -1);
            } else {
                cursor_restore_bg(ot, saved_x[field], saved_y[field], field);
            }
        } else {
            st->bg_saved = 1;
        }
        if (save_bg != 0) {
            if (field < 0) {
                saved_x[0] = x;
                saved_y[0] = y;
            } else {
                saved_x[field] = x;
                saved_y[field] = y;
            }
        }
    }
}
