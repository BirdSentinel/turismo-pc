extern char g_gtos_carcade_stream_busy_eu[];
extern int g_gtos_carcade_stream_state_eu;
extern int g_gtos_carcade_stream_slot_eu;
extern int g_gtos_carcade_stream_substep_eu;

int carcade_begin_read(void)
{
    int v1;

    v1 = *(char *)g_gtos_carcade_stream_busy_eu;
    if (!(v1 != 1)) {
        return 0;
    }
    *(char *)&g_gtos_carcade_stream_slot_eu = 0;
    *(char *)&g_gtos_carcade_stream_substep_eu = 0;
    *(char *)&g_gtos_carcade_stream_state_eu = 0;
    *(char *)g_gtos_carcade_stream_busy_eu = 1;
    return 1;
}
