extern int g_gtos_font_pitch;

extern int g_gtos_xa_track_loop_enable;

void xa_set_loop(int loop_enable)
{
    *(short *)&g_gtos_xa_track_loop_enable = loop_enable;
}
