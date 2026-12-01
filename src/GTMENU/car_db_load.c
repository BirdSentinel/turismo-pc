extern int g_gtmenu_car_db_ptr;
int load_carinf_db();

void car_db_load(void)
{
    g_gtmenu_car_db_ptr = load_carinf_db(0);
}
