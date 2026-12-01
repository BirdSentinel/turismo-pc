extern short k_gtos_asin_tbl[];

int fixed_asin(short x)
{
    int result;

    if (x < -4095)
        result = -1024;
    else if (x >= 4096)
        result = 1024;
    else if (x >= 0)
        result = k_gtos_asin_tbl[x];
    else
        result = (short)-k_gtos_asin_tbl[-x];
    return result;
}
