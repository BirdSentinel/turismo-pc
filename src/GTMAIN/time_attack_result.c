#include "lap_times.h"
#include "time_record.h"

typedef struct {
    unsigned short id;
    char pad[74];
} TimeAttackRaceEntry;

extern unsigned char g_gtmain_course_ranking_idx;
extern short g_gtmain_race_lap_limit;
extern char g_gtmain_race_entries[];
extern int g_gtmain_best_lap_record_ms;
extern int g_gtmain_new_best_lap_flag;
extern int g_gtmain_new_total_record_flag;
extern char g_gtmain_arcade_time_attack_rankings[];
extern char g_gtmain_sim_time_attack_rankings[];
extern char g_gtmain_replay_primary_buf[];
void update_ghost_replay(unsigned int a0);
int show_hifi_time_attack_result();
int show_time_attack_result();

int time_attack_result(int is_hifi)
{
    struct TimeRecord *rec;
    struct TimeRecord *list;
    struct TimeRecord *tab;
    unsigned int t;
    int i;
    int j;
    int flags;
    int (*fn)();

    if (is_hifi == 0) {
        tab = (struct TimeRecord *)(g_gtmain_arcade_time_attack_rankings + g_gtmain_course_ranking_idx * 180);
    } else {
        tab = (struct TimeRecord *)(g_gtmain_sim_time_attack_rankings + g_gtmain_course_ranking_idx * 180);
    }
    rec = tab;
    list = rec + 1;
    t = *(unsigned int *)g_gtmain_replay_primary_buf;
    for (i = 0; i < 8; i++) {
        if (list[i].time == 0 || t < list[i].time) {
            break;
        }
    }
    for (j = 7; j > i; j--) {
        list[j] = list[j - 1];
    }
    if (i < 8) {
        list[i].time = t;
        list[i].car = ((TimeAttackRaceEntry *)g_gtmain_race_entries)->id;
    } else {
        i = -1;
    }
    flags = (*(char *)&g_gtmain_new_total_record_flag != 0) << 1;
    if (*(char *)&g_gtmain_new_best_lap_flag != 0) {
        rec->time = g_gtmain_best_lap_record_ms;
        rec->car = ((TimeAttackRaceEntry *)g_gtmain_race_entries)->id;
        flags |= 1;
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    update_ghost_replay(t);
#else
    update_ghost_replay(flags & 2);
#endif
    fn = show_hifi_time_attack_result;
    if (is_hifi == 0) {
        fn = show_time_attack_result;
    }
    fn(flags, i, rec, list, g_gtmain_lap_times_ms, g_gtmain_race_lap_limit, t);
    return 0;
}
