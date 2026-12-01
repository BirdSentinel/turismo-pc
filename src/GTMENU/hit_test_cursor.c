extern int g_gtmenu_cursor_target_y;
extern int g_gtmenu_cursor_target_x;
extern int g_gtmenu_hovered_link_cmd;
int page_widgets_hit_test();
int page_link_hit_test();

int hit_test_cursor(void)
{
    int v1;
    int v2;
    int v3;
    int v4;
    int v5;
    int v6;

    v1 = (int)(char *)&g_gtmenu_cursor_target_x;
    v2 = (int)(char *)&g_gtmenu_cursor_target_y;
    v3 = *(short *)v1;
    v4 = *(short *)v2;
    page_widgets_hit_test(v3, v4);
    v5 = *(short *)v1;
    v6 = *(short *)v2;
    g_gtmenu_hovered_link_cmd = page_link_hit_test(v5, v6);
    return 0;
}
