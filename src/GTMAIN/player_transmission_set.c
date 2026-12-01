extern char g_gtmain_car0_phys_state[];
extern unsigned char g_gtmain_car0_trans_mode;
extern int g_gtmain_replay_primary_physics_opt;
int car_set_drive_modes();

int set_player_transmission(int trans_mode)
{
    int v1;

    v1 = car_set_drive_modes((int)g_gtmain_car0_phys_state, -1, -1, trans_mode);
    g_gtmain_car0_trans_mode = trans_mode;
    *(char *)&g_gtmain_replay_primary_physics_opt = trans_mode;
    return v1;
}
