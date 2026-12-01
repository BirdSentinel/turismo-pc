int car_db_get_table();

void *car_db_get_entry(int id)
{
    char *base;

    base = (char *)car_db_get_table(0xd) + 0x18;
#if defined(VERSION_US) || defined(VERSION_EU)
    return base + (id & 0xfff) * 0x1a8;
#else
    return base + (id & 0xfff) * 0x1c0;
#endif
}
