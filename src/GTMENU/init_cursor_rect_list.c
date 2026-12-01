struct CursorRectListBuffer {
    int count;
    char data[400];
    unsigned short x;
    unsigned short y;
};
struct CursorRectListState {
    struct CursorRectListBuffer *cur;
    struct CursorRectListBuffer def;
};
extern struct CursorRectListState g_gtmenu_nav_rect_state;
extern unsigned short g_gtmenu_cursor_cur_x;
extern unsigned short g_gtmenu_cursor_cur_y;
void crt_memset(void *, int, int);

static void init_cursor_rect_list(void)
{
    crt_memset(g_gtmenu_nav_rect_state.def.data, 0, 400);
    g_gtmenu_nav_rect_state.def.count = 0;
    g_gtmenu_nav_rect_state.cur = &g_gtmenu_nav_rect_state.def;
    g_gtmenu_nav_rect_state.def.x = g_gtmenu_cursor_cur_x;
    g_gtmenu_nav_rect_state.def.y = g_gtmenu_cursor_cur_y;
}
