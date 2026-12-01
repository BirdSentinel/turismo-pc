#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

int get_pad_state(int);
void reset_pad_state(char *);
void mouse_state_init(int);

extern unsigned short g_gtmenu_input_viewport_dims[][2];
extern char g_gtmenu_cursor_clip_rects[];
extern char g_gtmenu_input_repeat_cfg[];
extern short g_gtmenu_pointer_x, g_gtmenu_pointer_y;
extern short g_gtmenu_pointer_min_x, g_gtmenu_pointer_min_y, g_gtmenu_pointer_max_x, g_gtmenu_pointer_max_y;

void init_input(void)
{
    RECT r;
    unsigned short w, h, x, y;

    reset_pad_state((char *)get_pad_state(0));
    reset_pad_state((char *)get_pad_state(1));
    mouse_state_init((int)g_gtmenu_input_repeat_cfg);
    g_gtmenu_pointer_x = 320;
    r.x = r.y = 0;
    g_gtmenu_pointer_y = 154;
    r.w = g_gtmenu_input_viewport_dims[12][0] - 32;
    /* kept: the plain form compiles differently; cause not established */
    w = *(volatile unsigned short *)&r.w;
    r.h = g_gtmenu_input_viewport_dims[12][1] - 32;
    h = *(volatile unsigned short *)&r.h;
    ((RECT *)g_gtmenu_cursor_clip_rects)[0] = r;
    r.w = g_gtmenu_input_viewport_dims[0][0];
    x = (unsigned short)r.x;
    r.h = g_gtmenu_input_viewport_dims[0][1];
    y = (unsigned short)r.y;
    ((RECT *)g_gtmenu_cursor_clip_rects)[1] = r;
    g_gtmenu_pointer_min_x = x;
    g_gtmenu_pointer_min_y = y;
    g_gtmenu_pointer_max_x = x + w - 1;
    g_gtmenu_pointer_max_y = y + h - 1;
}

