extern char g_gtmenu_garage_cars[];

void *garage_get_car(int slot_index)
{
    char *base = g_gtmenu_garage_cars;

    if (slot_index < 0) {
        return 0;
    }
    return base + slot_index * 96;
}
