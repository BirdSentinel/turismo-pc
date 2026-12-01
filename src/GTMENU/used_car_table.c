extern int g_gtmenu_used_car_lot_ptr;
extern int g_gtmenu_raw_arc_base;

void used_car_table_bind(void)
{
    int v1;

    v1 = g_gtmenu_raw_arc_base;
    g_gtmenu_used_car_lot_ptr = v1 + *(int *)(v1 + 0x40);
}
