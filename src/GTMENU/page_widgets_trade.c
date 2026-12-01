/* Adds the LIST_TRADE widget for an area and stores value in the list head's widget. */
extern const char g_menu_key_3[];
extern int g_gtmenu_widget_list;
int page_widget_type_from_name();
void page_widgets_append();

static void page_widgets_add_trade(int value, int area)
{
    int type;

    type = page_widget_type_from_name((int)g_menu_key_3);
    page_widgets_append(type, area);
    *(int *)(g_gtmenu_widget_list + 8) = value;
}
