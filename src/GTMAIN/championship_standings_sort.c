struct Entry {
    char before_next_padding[8];
    struct Entry *next;
    char padC[24];
    unsigned short index;
    unsigned short key;
    char tail_padding[3340];
};

extern signed char g_gtmain_champ_place_points[20];
extern int g_gtmain_champ_standings_head;
extern int g_gtmain_champ_overall_place;
extern char g_gtmain_car_slots[];
extern short g_gtmain_active_car_count;

void sort_championship_standings(void)
{
    int i;
    struct Entry *entry;
    struct Entry *prev;
    struct Entry *curr;
    unsigned short key;

    g_gtmain_champ_standings_head = 0;
    for (i = 0; i < g_gtmain_active_car_count; i++) {
        entry = &((struct Entry *)g_gtmain_car_slots)[i];
        prev = 0;
        curr = (struct Entry *)g_gtmain_champ_standings_head;
        key = (entry->key += g_gtmain_champ_place_points[entry->index]);
        while (curr != 0 && key < curr->key) {
            prev = curr;
            curr = curr->next;
        }
        entry->next = curr;
        if (prev == 0)
            g_gtmain_champ_standings_head = (int)entry;
        else
            prev->next = entry;
    }
    entry = (struct Entry *)g_gtmain_car_slots;
    curr = (struct Entry *)g_gtmain_champ_standings_head;
    for (i = 0; curr != entry; i++)
        curr = curr->next;
    *(unsigned char *)&g_gtmain_champ_overall_place = i;
}
