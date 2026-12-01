extern int g_gtmenu_mc_last_result;
extern char g_gtmenu_trade_mc_req[];
extern int g_gtmenu_trade_save_buf_ptr;
extern const char game_data_file_name[];
int trade_set_page();
int mc_request_read();

void trade_read_card(void)
{
    int next;

    switch (*(unsigned short *)&g_gtmenu_mc_last_result) {
    case 1:
        switch (mc_request_read((int)g_gtmenu_trade_mc_req, (int)game_data_file_name, g_gtmenu_trade_save_buf_ptr, 5)) {
        case 1:
            next = 13;
            break;
        case 2:
            next = 11;
            break;
        default:
            next = 2;
            break;
        }
        break;
    case 3:
        next = 8;
        break;
    case 2:
        next = 9;
        break;
    case 5:
        next = 10;
        break;
    case 0:
    case 4:
    default:
        return;
    }
    trade_set_page(next);
}
