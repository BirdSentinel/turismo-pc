extern short k_gtmain_asin_q12_table[];

int asin_fixed(short x)
{
    int ret;

    if (x <= -4096)
        ret = -1024;
    else if (x >= 4096)
        ret = 1024;
    else if (x >= 0)
        ret = k_gtmain_asin_q12_table[x];
    else
        ret = (short)-k_gtmain_asin_q12_table[-x];
    return ret;
}
