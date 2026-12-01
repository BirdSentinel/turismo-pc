typedef struct { char pad[0x26]; unsigned short point; } LoadCar;
extern short g_gtmain_total_entrant_slots;
extern unsigned short g_gtmain_champ_points[];
extern char g_gtmain_car_slots[];
void setting_save_list_input_us(char *);

void load_championship_points(void)
{
    int i;

    for (i = 0; i < g_gtmain_total_entrant_slots; i++) {
        ((LoadCar *)(g_gtmain_car_slots + i * 3380))->point = g_gtmain_champ_points[i];
    }
    setting_save_list_input_us("Load");
}
