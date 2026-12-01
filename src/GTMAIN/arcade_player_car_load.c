struct ArcadeCarSelectEntry {
    unsigned short id;
    unsigned char f2, f3, f4, f5;
};
struct ArcadeCarSpecRecord {
    unsigned short flags;
    char pad[90];
    unsigned char b92, b93, b94;
};
extern short g_gtmain_player_car_entry;
extern short g_gtmain_player_car_ids[];
extern char g_gtmain_player_car_records[];
void *crt_memcpy(void *, const void *, unsigned int);
char *find_car_spec_record(int, char *, int);
void load_arcade_player_car_gtmain(int a0, char *buf)
{
    struct ArcadeCarSelectEntry *e = (struct ArcadeCarSelectEntry *)&g_gtmain_player_car_entry + a0;
    short id = e->id;
    struct ArcadeCarSpecRecord *rec;
    int t;
    int n;

    g_gtmain_player_car_ids[a0] = id;
    t = id;
    rec = (struct ArcadeCarSpecRecord *)g_gtmain_player_car_records + a0;
    n = 1;
    if (e->f5) {
        n = 2;
    }
    crt_memcpy(rec, find_car_spec_record(t, buf, n), 96);
    t = rec->flags;
    rec->flags = t | (e->f2 << 12);
    rec->b92 = e->f3;
    rec->b93 = e->f4;
    rec->b94 = e->f5;
}
