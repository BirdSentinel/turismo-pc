#include "psx_hw.h"

/* The cursor point, one slot per interlace field. */
struct CursorPos {
    short x[2];
    short y[2];
};
extern struct CursorPos g_gtmenu_cursor_saved_pos;

void store_cursor_pos(short x, short y, int by_field)
{
    if (by_field == 0) {
        g_gtmenu_cursor_saved_pos.x[0] = x;
        g_gtmenu_cursor_saved_pos.y[0] = y;
    } else {
        int field = (*(volatile unsigned int *)GPU_STATUS_ADDR >> 31) ^ 1;
        g_gtmenu_cursor_saved_pos.x[field] = x;
        g_gtmenu_cursor_saved_pos.y[field] = y;
    }
}
