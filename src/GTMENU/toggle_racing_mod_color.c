extern signed char g_gtmenu_part_preview_livery_idx;
void car_preview_set_color_gtmenu(int, int);

void toggle_racing_mod_color(void)
{
    g_gtmenu_part_preview_livery_idx ^= 1;
    car_preview_set_color_gtmenu(0, g_gtmenu_part_preview_livery_idx);
}
