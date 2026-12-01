extern int g_gtmain_pit_dialog_open_flag;
extern int g_gtmain_pit_dialog_width;
extern int g_gtmain_pit_dialog_height;
extern int g_gtmain_pit_dialog_margin_y;
extern int g_gtmain_pit_dialog_row_step;
extern int g_gtmain_pit_dialog_scroll_pos;
int menu_call_callback();

void pit_menu_open(int menu, int screen)
{
    menu_call_callback(*(int *)(screen + 0x10));
    *(char *)&g_gtmain_pit_dialog_open_flag = 0;
    *(int *)(menu + 0xc0) = screen;
    *(short *)&g_gtmain_pit_dialog_width = 0x140;
    *(short *)&g_gtmain_pit_dialog_height = 0xd0;
    *(short *)&g_gtmain_pit_dialog_margin_y = 0x14;
    *(char *)&g_gtmain_pit_dialog_scroll_pos = 0;
    *(short *)&g_gtmain_pit_dialog_row_step = 0xd;
}
