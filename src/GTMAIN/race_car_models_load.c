extern unsigned char g_gtmain_configured_car_count;
extern unsigned char g_gtmain_session_settings[];
extern unsigned char g_gtmain_active_event_kind;
extern short g_gtmain_total_entrant_slots;
extern short g_gtmain_active_car_count;
extern int replay_mode;
extern short g_gtmain_race_display_timing_0[];
extern char g_gtmain_car_staging_buf_0[];
extern char g_gtmain_race_prim_pool_0[];
extern char g_gtmain_race_entries[];
void setup_car_entries();
void set_course_car_lighting();
void load_car_archive_header();
int load_car_models();

void sync_replay_car_count_west();

asm(".extern g_gtmain_race_display_timing_0, 6");

int load_race_car_models(void)
{
    char *bufs[6];
    unsigned char *s;
    char *p;
    char *q;
    int n;
    int i;
    unsigned int enabled;

    g_gtmain_total_entrant_slots = 6;
    n = g_gtmain_configured_car_count;
    s = g_gtmain_session_settings;
    g_gtmain_active_car_count = n;
#if defined(VERSION_US) || defined(VERSION_EU)
    if (g_gtmain_active_event_kind == 1)
#else
    if (g_gtmain_active_event_kind == 1 && replay_mode == 0)
#endif
    {
#if defined(VERSION_US) || defined(VERSION_EU)
        __asm__("lbu %0,10102(%1)" : "=r"(enabled) : "r"(s), "m"(s[10102]), "r"(n));
#else
        __asm__("lbu %0,10098(%1)" : "=r"(enabled) : "r"(s), "m"(s[10098]));
#endif
        if (enabled)
            g_gtmain_active_car_count = n + 1;
    }
    if (g_gtmain_race_display_timing_0[0] != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        sync_replay_car_count_west();
#endif
        return 0;
    }
    g_gtmain_race_display_timing_0[0] = 1;
    g_gtmain_race_display_timing_0[1] = 0;
    setup_car_entries();
    for (i = 0; i < 6; i++) {
        bufs[i] = g_gtmain_car_staging_buf_0 + i * 0x6000;
    }
    set_course_car_lighting();
    p = g_gtmain_race_prim_pool_0;
#if defined(VERSION_US) || defined(VERSION_EU)
    load_car_archive_header(p, 0x5000);
    q = p + 0x5000;
#else
    load_car_archive_header(p, 0x4000);
    q = p + 0x4000;
#endif
    load_car_models(g_gtmain_race_entries, g_gtmain_active_car_count, bufs, q);
    __asm__("" : : "r"(q));
#if defined(VERSION_US) || defined(VERSION_EU)
    sync_replay_car_count_west();
#endif
    return 1;
}
