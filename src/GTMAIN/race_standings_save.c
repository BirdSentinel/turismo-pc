typedef struct Car {
    char lead_padding[4];
    struct Car *next;
    char between_next_and_kind_padding[0x12];
    short kind;
    char pad1C[0xD18];
} Car;

extern int g_gtmain_race_order_list_head;
extern int replay_mode;
extern signed char g_gtmain_player_car_slot_meta[];

void record_player_positions(void)
{
    Car *car;
    int i;

    i = 0;
    for (car = (Car *)g_gtmain_race_order_list_head; car != 0; car = car->next) {
        switch (car->kind) {
        case 1:
            g_gtmain_player_car_slot_meta[1] = i;
            break;
        case 2:
            g_gtmain_player_car_slot_meta[4] = i;
            break;
        }
        i++;
    }
}

void commit_player_positions(void)
{
    if (replay_mode == 0) {
        g_gtmain_player_car_slot_meta[2] = g_gtmain_player_car_slot_meta[1];
        g_gtmain_player_car_slot_meta[5] = g_gtmain_player_car_slot_meta[4];
    }
}

typedef struct RaceLinkEntry {
    char before_next_padding[4];
    struct RaceLinkEntry *next;
    struct RaceLinkEntry *savedNext;
    char padC[0xD28];
} RaceLinkEntry;

extern int g_gtmain_champ_standings_head;
extern short g_gtmain_total_entrant_slots;
extern char g_gtmain_car_slots[];

void snapshot_race_standings(void)
{
    int i;
    RaceLinkEntry *car;

    g_gtmain_champ_standings_head = g_gtmain_race_order_list_head;
    for (i = 0; i < g_gtmain_total_entrant_slots; i++) {
        car = &((RaceLinkEntry *)g_gtmain_car_slots)[i];
        car->savedNext = car->next;
    }
}
