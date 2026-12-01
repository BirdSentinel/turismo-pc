extern int g_gtmain_xa_play_loop_flag;
extern int g_gtmain_active_xa_track_id;
void play_xa_track(int, int);
void init_car_engines();
void cd_set_drive_mode();

void start_race_sound(void)
{
    int v1;
    int v2;

    cd_set_drive_mode(0);
    v1 = *(char *)&g_gtmain_active_xa_track_id;
    v2 = *(char *)&g_gtmain_xa_play_loop_flag;
    play_xa_track(v1, v2);
    init_car_engines();
}
