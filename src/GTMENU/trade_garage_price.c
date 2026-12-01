extern char *g_gtmenu_trade_save_buf_ptr;

int trade_garage_get_price(int idx)
{
    return ((int *)(g_gtmenu_trade_save_buf_ptr + 0x21c))[idx];
}
