extern unsigned short g_gtmenu_cur_page_id;
int menu_play_sfx_gtmenu();
void confirm_open();

void open_machine_test_notice(void)
{
    menu_play_sfx_gtmenu(6);
    confirm_open(4, 0, *(unsigned short *)&g_gtmenu_cur_page_id, 2);
}
