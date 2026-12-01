extern int g_gtmain_champ_event_opponents_view;
extern char g_gtmain_player_car_records[];
extern int g_gtmain_active_series_or_license_class;
void generate_opponent_lineup();

void setup_championship_opponents(void)
{
    unsigned short packed = *(unsigned short *)&g_gtmain_player_car_records;
    int low = (packed & 0xfff) - 1;
    unsigned int index = *(unsigned char *)&g_gtmain_active_series_or_license_class;

    generate_opponent_lineup(*(int *)((int)&g_gtmain_champ_event_opponents_view + index * 24), 5, low, packed >> 12);
}
