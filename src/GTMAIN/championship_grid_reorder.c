struct ChampionshipCarSpecCopy {
    short data[193];
};
struct ChampionshipRaceEntryCopy {
    int data[19];
};
extern struct ChampionshipCarSpecCopy g_gtmain_car_specs[6];
extern struct ChampionshipRaceEntryCopy g_gtmain_race_entries[6];
extern short g_gtmain_champ_points[6];
extern short g_gtmain_ai_car_packed_ids[6];
extern unsigned char g_gtmain_grid_order_map[6];
void print_championship_ranks(char *);
void promote_player_rank_slot(void);
void crt_memcpy(void *, void *, int);
void setting_save_list_input_us(char *);

void reorder_championship_grid(void)
{
    struct ChampionshipCarSpecCopy saved_car_specs[6];
    struct ChampionshipRaceEntryCopy saved_race_entries[6];
    short saved_champ_points[6];
    short saved_ai_car_ids[6];
    int i;
    print_championship_ranks("PrevRank");
    promote_player_rank_slot();
    print_championship_ranks("PostRank");
    crt_memcpy(saved_car_specs, g_gtmain_car_specs, sizeof(saved_car_specs));
    crt_memcpy(saved_race_entries, g_gtmain_race_entries, sizeof(saved_race_entries));
    crt_memcpy(saved_champ_points, g_gtmain_champ_points, sizeof(saved_champ_points));
    crt_memcpy(saved_ai_car_ids, g_gtmain_ai_car_packed_ids, sizeof(saved_ai_car_ids));
    setting_save_list_input_us("PrevAdj");
    for (i = 0; i < 6; i++) {
        int dst = g_gtmain_grid_order_map[i];
        g_gtmain_car_specs[dst] = saved_car_specs[i];
        g_gtmain_race_entries[dst] = saved_race_entries[i];
        g_gtmain_champ_points[dst] = saved_champ_points[i];
        if (i != 0) {
            g_gtmain_ai_car_packed_ids[dst - 1] = saved_ai_car_ids[i - 1];
        }
    }
    setting_save_list_input_us("PostAdj");
}
