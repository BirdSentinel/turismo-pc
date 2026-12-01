extern int g_gtmenu_selected_garage_idx;

int garage_get_current_car(void)
{
    int v1;

    v1 = *(short *)&g_gtmenu_selected_garage_idx;
    return v1;
}
