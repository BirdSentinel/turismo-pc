extern short g_gtmain_race_display_timing_0[3];
extern char g_gtmain_car_param_db_buf[];
void init_race_car_specs();
int reset_loaded_course();

void init_ghost_car_spec(int start_kind)
{
    int v1;

    v1 = g_gtmain_race_display_timing_0[0];
    if (v1 == 0) {
        init_race_car_specs((int)g_gtmain_car_param_db_buf, start_kind, 1, 3);
        reset_loaded_course();
    }
}
