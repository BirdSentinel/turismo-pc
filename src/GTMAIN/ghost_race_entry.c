extern int g_gtmain_entry1_car_id;
extern int g_gtmain_entry1_car_color;
extern int g_gtmain_entry1_grid_slot;
extern char g_gtmain_p2_car_record[];
extern int g_gtmain_replay_ghost_car_flags;
extern char g_gtmain_replay_ghost_car_spec[];
int crt_memcpy();

void setup_ghost_race_entry(void)
{
    int v1;
    unsigned int v2;
    unsigned short v3;

    v1 = (int)g_gtmain_p2_car_record;
    crt_memcpy(v1, (int)g_gtmain_replay_ghost_car_spec, 0x60);
    v2 = *(unsigned short *)v1;
    v3 = *(unsigned short *)&g_gtmain_replay_ghost_car_flags;
    *(char *)&g_gtmain_entry1_grid_slot = 0;
    *(short *)&g_gtmain_entry1_car_id = v3;
    *(char *)&g_gtmain_entry1_car_color = (char)((unsigned int)v2 >> 0xc);
}
