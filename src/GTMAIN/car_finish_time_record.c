extern int g_gtmain_race_lap_limit;
extern int g_gtmain_car0_finish_time;

static void record_car_finish_time(int index, int value, int lap_time, int finish_time)
{
    int limit;
    int offset;

    limit = *(short *)&g_gtmain_race_lap_limit;
    if (limit > 0 && value == limit) {
        offset = index * 13;
        ((int *)&g_gtmain_car0_finish_time)[offset + (offset << 6)] = finish_time;
    }
}
