extern short g_gtmain_lap_banner_style_idx;
extern short lap_time_display_frames;
extern char g_gtmain_lap_time_text_buf[];
void draw_lap_record_banner(int, char *);

void draw_lap_time_banner(void)
{
    int v1;
    int v2;

    v1 = lap_time_display_frames;
    if (v1 != 0) {
        v2 = g_gtmain_lap_banner_style_idx;
        draw_lap_record_banner(v2, g_gtmain_lap_time_text_buf);
    }
}
