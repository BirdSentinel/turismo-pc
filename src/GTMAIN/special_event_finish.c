extern int g_gtmain_active_stage_phase;
int start_max_speed_finish_gtmain();

int special_event_finish(void)
{
    if (*(unsigned char *)&g_gtmain_active_stage_phase == 2)
        return start_max_speed_finish_gtmain();
    return 2;
}
