extern unsigned short k_gtmain_car_vram_tex_slots[];
extern unsigned short k_gtmain_car_vram_clut_coords[];
extern signed char g_gtmain_player_car_slot_meta[];
extern char g_gtmain_race_entries[];
extern unsigned char g_gtmain_active_event_kind;
void shift_opponent_grid_slots(int);
void setup_player_race_entry(int);
void setup_ghost_race_entry(void);
void setup_opponent_race_entries(void);
int get_car_file(void);
void set_car_loader(int, unsigned short *, unsigned short *, int, unsigned short);
int crt_memset();

void setup_car_entries(void)
{
    crt_memset((int)g_gtmain_race_entries, 0, 0x1c8);
    setup_opponent_race_entries();
    switch (g_gtmain_active_event_kind) {
    case 2:
        setup_player_race_entry(0);
        setup_player_race_entry(1);
        break;
    case 1:
        setup_player_race_entry(0);
        setup_ghost_race_entry();
        break;
    default:
        shift_opponent_grid_slots(g_gtmain_player_car_slot_meta[0]);
        setup_player_race_entry(0);
        break;
    }
    set_car_loader(get_car_file(), k_gtmain_car_vram_tex_slots, k_gtmain_car_vram_clut_coords, 6, 0xe);
}
