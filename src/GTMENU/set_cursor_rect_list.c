struct CursorRectListBuf {
    int count;
    int data[1];
};
struct CursorRectSetState {
    struct CursorRectListBuf *cur;
    struct CursorRectListBuf def;
};
extern struct CursorRectSetState g_gtmenu_nav_rect_state;
extern int *g_gtmenu_nav_rects;
extern int g_gtmenu_nav_rect_count;

void set_cursor_rect_list(struct CursorRectListBuf *rect_list)
{
    if (rect_list != 0) {
        g_gtmenu_nav_rect_state.cur = rect_list;
        g_gtmenu_nav_rects = rect_list->data;
        g_gtmenu_nav_rect_count = rect_list->count;
    } else {
        g_gtmenu_nav_rect_state.cur = &g_gtmenu_nav_rect_state.def;
        g_gtmenu_nav_rects = g_gtmenu_nav_rect_state.def.data;
        g_gtmenu_nav_rect_count = g_gtmenu_nav_rect_state.def.count;
    }
}
