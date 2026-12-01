/* Supplies the text and countdown for the lap time overlay. */
extern short g_gtmain_lap_banner_style_idx;
extern short lap_time_display_frames;
extern char g_gtmain_lap_time_text_buf[];
extern int frame_rate;
int format_race_time();

static void show_lap_time_banner(int car, int lap, int race_time, int lap_time)
{
    int rate;

    format_race_time(g_gtmain_lap_time_text_buf, lap_time);
    rate = frame_rate;
    g_gtmain_lap_banner_style_idx = 1;
    lap_time_display_frames = rate * 3;
}
