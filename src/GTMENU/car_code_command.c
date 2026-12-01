extern unsigned short g_gtmenu_cur_page_id;
int menu_play_sfx_gtmenu();
int car_db_find_by_code();
void carinfo_open_car();
int find_carcode_index();
int crt_strcpy();

int car_code_command(char *text)
{
    char buf[8];
    int i;
    int handled = 0;
    char *name = text + 2;

    if (text[0] == 'C' && text[1] == 'C') {
        crt_strcpy(buf, name);
        for (i = 0; i < 5; i++)
            buf[i] |= 0x20;
        if (find_carcode_index(buf) >= 0) {
            menu_play_sfx_gtmenu(5);
            carinfo_open_car((unsigned short)car_db_find_by_code(buf), g_gtmenu_cur_page_id);
        } else {
            menu_play_sfx_gtmenu(6);
        }
        handled = 1;
    }
    return handled;
}
