extern unsigned short g_gtmenu_cur_page_id;
int item_list_get_node();
int item_list_primary();
int menu_play_sfx_gtmenu();
int carinfo_open_list();
int carinfo_open_garage();

void car_list_select_item(int index)
{
    switch (*(unsigned short *)&g_gtmenu_cur_page_id) {
    case 0x35:
    case 0x39:
    case 0x3d:
    case 0x41:
    case 0x45:
    case 0x49:
    case 0x4d:
    case 0x51:
    case 0x55:
    case 0x59:
    case 0x5a:
    case 0x5b:
    case 0x5c:
    case 0x5d:
    case 0x5e:
    case 0x5f:
    case 0x60:
    case 0x61:
    case 0x62:
    case 0x63:
        menu_play_sfx_gtmenu(5);
        carinfo_open_list(item_list_get_node(item_list_primary(), index), *(unsigned short *)&g_gtmenu_cur_page_id);
        break;
    case 0x6e:
        menu_play_sfx_gtmenu(5);
        carinfo_open_garage(index, *(unsigned short *)&g_gtmenu_cur_page_id);
        break;
    }
}
