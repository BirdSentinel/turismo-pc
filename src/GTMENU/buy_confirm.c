extern signed char g_gtmenu_part_already_owned;
extern int g_gtmenu_part_unavailable;
extern int g_gtmenu_part_buy_blocked;
extern int g_gtmenu_tune_selected_part_ptr;
extern unsigned short g_gtmenu_cur_page_id;
extern unsigned short g_gtmenu_cur_page_sub_id;
int menu_play_sfx_gtmenu();
int part_format_name();
void confirm_open();

int open_buy_part_confirm(void)
{
    unsigned char unavailable;
    int item;
    int opened;
    int text;
    int page;

    unavailable = *(unsigned char *)&g_gtmenu_part_unavailable;
    item = g_gtmenu_cur_page_sub_id;
    if (unavailable != 0 || *(unsigned char *)&g_gtmenu_part_buy_blocked != 0 || *(unsigned char *)&g_gtmenu_part_already_owned != 0 || g_gtmenu_tune_selected_part_ptr == 0) {
        menu_play_sfx_gtmenu(6);
        opened = 0;
    } else {
        menu_play_sfx_gtmenu(5);
        if ((unsigned char)((unsigned int)(item - 0x16) < 4) != 0 || (unsigned char)((unsigned int)(item - 0x21) < 3) != 0) {
            text = part_format_name(g_gtmenu_tune_selected_part_ptr, 0);
            page = 1;
        } else {
            text = part_format_name(g_gtmenu_tune_selected_part_ptr, 0);
            page = 0;
        }
        confirm_open(page, text, g_gtmenu_cur_page_id, 1);
        opened = 1;
    }
    return opened;
}
