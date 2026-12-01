extern int g_gtmenu_mc_last_result;
extern int g_gtmenu_trade_save_buf_ptr;
void save_unpack_car_ids();
int trade_set_page();
int save_checksum_ok();

typedef struct {
    char card_header_padding[0x200];
    int save_header_reserved;
    int credits;
    int game_day;
    char pad20c[0xe];
    short car_count;
} GameDataFile;

#if defined(VERSION_US)
void rebuild_garage_catalogs_us(void);
#elif defined(VERSION_EU)
void rebuild_garage_catalogs_eu(void);
#else
void shop_build_trade_list(void);
#endif

void trade_check_data(void)
{
    switch (*(unsigned short *)&g_gtmenu_mc_last_result) {
    case 1:
        if (save_checksum_ok(g_gtmenu_trade_save_buf_ptr + 0x200) == 0) {
            trade_set_page(12);
            break;
        }
        if (((GameDataFile *)g_gtmenu_trade_save_buf_ptr)->game_day == 0 ||
            ((GameDataFile *)g_gtmenu_trade_save_buf_ptr)->car_count == 0) {
            trade_set_page(14);
            break;
        }
        save_unpack_car_ids(g_gtmenu_trade_save_buf_ptr + 0x200);
#if defined(VERSION_US)
        rebuild_garage_catalogs_us();
#elif defined(VERSION_EU)
        rebuild_garage_catalogs_eu();
#else
        shop_build_trade_list();
#endif
        trade_set_page(3);
        break;
    case 2:
    case 3:
    case 5:
        trade_set_page(11);
        break;
    case 0:
    case 4:
        break;
    }
}
