extern int g_gtmenu_car_db_ptr;
int heap_free();

static int car_db_free(void)
{
    int v1;

    v1 = heap_free(g_gtmenu_car_db_ptr);
    g_gtmenu_car_db_ptr = 0;
    return v1;
}
