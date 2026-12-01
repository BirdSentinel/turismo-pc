extern int g_gtmain_video_rate_div;

void video_set_vsync_interval(int interval)
{
    g_gtmain_video_rate_div = interval;
}
