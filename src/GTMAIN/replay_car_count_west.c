extern int replay_mode;
extern int g_gtmain_eu_cfg_car_count;
extern int g_gtmain_eu_active_car_count;
extern int g_gtmain_eu_active_event_kind;

void sync_replay_car_count_west(void)
{
    unsigned char v1;

    v1 = *(unsigned char *)&g_gtmain_eu_active_event_kind;
    if (v1 == 1 && replay_mode == v1) {
        *(short *)&g_gtmain_eu_active_car_count = (short)*(unsigned char *)&g_gtmain_eu_cfg_car_count;
    }
}
