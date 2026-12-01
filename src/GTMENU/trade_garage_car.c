extern char *g_gtmenu_trade_save_buf_ptr;

char *trade_garage_get_car(int idx)
{
    int off = idx * 96 + 940;
    return off + g_gtmenu_trade_save_buf_ptr;
}
