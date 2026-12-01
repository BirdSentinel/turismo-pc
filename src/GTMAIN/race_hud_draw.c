extern char g_gtmain_car_slots[];
void draw_meter(int, int, int, char *);
void draw_race_status_banner(int, int, char *);
void draw_lap_counter(int, int, int, char *);
#ifdef VERSION_US
void draw_player_race_position_us();
#elif defined(VERSION_EU)
void draw_player_race_position_eu();
#else
void draw_player_race_position();
#endif
void draw_course_map(int, int, int);

void draw_race_hud(int a0)
{
    char *p = g_gtmain_car_slots;
#ifdef VERSION_EU
    draw_meter(a0, 238, 158, p);
    draw_race_status_banner(a0, 68, p);
    draw_lap_counter(a0, 16, 8, p);
#else
    draw_meter(a0, 238, 150, p);
    draw_race_status_banner(a0, 68, p);
    draw_lap_counter(a0, 16, 16, p);
#endif
#ifdef VERSION_US
    draw_player_race_position_us(a0, p, 0);
#elif defined(VERSION_EU)
    draw_player_race_position_eu(a0, p, 0);
#else
    draw_player_race_position(a0, p, 0);
#endif
    draw_course_map(a0, 16, 144);
}
