extern int g_gtmenu_selected_garage_idx;

void garage_set_current_car(int garage_index)
{
    *(short *)&g_gtmenu_selected_garage_idx = garage_index;
}
