extern unsigned char g_gtmain_grid_order_map[];

void promote_player_rank_slot(void)
{
    int v = g_gtmain_grid_order_map[0];
    if (v != 0) {
        int i;
        g_gtmain_grid_order_map[0] = 0;
        for (i = 1; i < 6; i++) {
            if (g_gtmain_grid_order_map[i] < v) {
                g_gtmain_grid_order_map[i]++;
            }
        }
    }
}
