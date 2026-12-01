extern int g_gtmenu_vs_state_ptr;
extern int g_gtmenu_active_event_handler;
extern unsigned short g_gtmenu_prev_page_id;
extern unsigned short g_gtmenu_cur_page_id;
int vs_course_event();
void scroll_list_set_active_gtmenu();
int load_menu_page();
void set_pad2_enabled();

void vs_course_open(void)
{
    unsigned short v1;

    scroll_list_set_active_gtmenu(0);
    set_pad2_enabled(0);
    v1 = *(unsigned short *)&g_gtmenu_cur_page_id;
    g_gtmenu_active_event_handler = (int)vs_course_event;
    *(short *)&g_gtmenu_cur_page_id = 0x296;
    *(short *)&g_gtmenu_prev_page_id = v1;
    load_menu_page((int)"vs-course.htm");
    *(short *)g_gtmenu_vs_state_ptr = 4;
}
