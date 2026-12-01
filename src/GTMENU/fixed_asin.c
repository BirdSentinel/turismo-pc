extern short k_gtmenu_asin_table[];

int fixed_asin(short x)
{
    int ret;

    if (x <= -4096) {
        return -1024;
    }
    if (x >= 4096) {
        return 1024;
    }
    ret = x >= 0 ? k_gtmenu_asin_table[x] : (short)-k_gtmenu_asin_table[-x];
    return ret;
}
