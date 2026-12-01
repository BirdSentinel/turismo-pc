extern unsigned short g_gtmain_champ_points[];
extern unsigned char g_gtmain_grid_order_map[];
void printf();

void setting_save_list_input_us(char *a0)
{
    int i;
    printf("%s - point:", a0);
    for (i = 0; i < 6; i++) {
        printf(" %d", g_gtmain_champ_points[i]);
    }
    printf("\n");
}

void print_championship_ranks(char *a0)
{
    int i;
    printf("%s - point:", a0);
    for (i = 0; i < 6; i++) {
        printf(" %d", g_gtmain_grid_order_map[i]);
    }
    printf("\n");
}
