#include "lap_times.h"

struct RunConfig {
    int lead_padding[3];
    int value;
    unsigned short setting;
    short tail_padding[5];
};
struct RunPair {
    struct RunConfig first;
    struct RunConfig second;
};
extern char g_gtmain_replay_primary_buf[];
extern unsigned char g_gtmain_course_ranking_idx;
extern int g_gtmain_new_best_lap_flag;
extern int g_gtmain_new_total_record_flag;
extern int g_gtmain_best_lap_record_ms, g_gtmain_best_total_record_ms;
struct RaceEntryRecord {
    unsigned short f0;
    unsigned char f2;
    unsigned char f3;
    unsigned char pad[72];
};
extern struct RaceEntryRecord g_gtmain_race_entries[];
extern short g_gtmain_race_lap_limit;
void update_ghost_replay(unsigned int);
int show_time_trial_result(int, int, int, int, int, int);
int show_hifi_time_trial_result(int, int, int, int, int, int);

void store_free_run_record(int mode)
{
    char *data = g_gtmain_replay_primary_buf;
    struct RunPair *base;
    struct RunConfig *first;
    int mask;
    struct RunConfig *second;
    int (*run)(int, int, int, int, int, int);
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned int total;
    base = (struct RunPair *)(data - 4740);
#else
    base = (struct RunPair *)(data - 4736);
#endif
    if (mode == 0) {
        base -= 21;
    }
    first = &base[g_gtmain_course_ranking_idx].first;
    mask = 0;
    second = first;
    ++second;
    if (*(char *)&g_gtmain_new_total_record_flag != 0) {
        second->value = g_gtmain_best_total_record_ms;
        second->setting = g_gtmain_race_entries[0].f0;
        mask = 2;
    }
    if (*(char *)&g_gtmain_new_best_lap_flag != 0) {
        first->value = g_gtmain_best_lap_record_ms;
        first->setting = g_gtmain_race_entries[0].f0;
        mask |= 1;
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    total = *(unsigned int *)data;
    update_ghost_replay(total);
#else
    update_ghost_replay(mask & 2);
#endif
    run = show_hifi_time_trial_result;
    if (mode == 0) {
        run = show_time_trial_result;
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    run(mask, (int)first, (int)second, (int)g_gtmain_lap_times_ms, g_gtmain_race_lap_limit, total);
#else
    run(mask, (int)first, (int)second, (int)g_gtmain_lap_times_ms, g_gtmain_race_lap_limit, *(int *)data);
#endif
}
