extern short g_gtmain_car_engine_loaded_ids[];

static void reset_engine_bank_cache(void)
{
    g_gtmain_car_engine_loaded_ids[0] = -1;
    g_gtmain_car_engine_loaded_ids[1] = -1;
    g_gtmain_car_engine_loaded_ids[2] = -1;
    g_gtmain_car_engine_loaded_ids[3] = -1;
}
