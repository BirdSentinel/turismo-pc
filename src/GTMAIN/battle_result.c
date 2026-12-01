#include "time_record.h"
#include "race_entry.h"

extern int g_gtmain_p1_battle_finish_time;
extern int g_gtmain_p2_battle_finish_time;
void show_vs_battle_result(int, int, int);

int battle_result(void)
{
    struct TimeRecord rank;
    struct TimeRecord *p;
    int winner;
    unsigned int time2;
    unsigned int time1;

    winner = 0;
    time2 = g_gtmain_p2_battle_finish_time;
    time1 = g_gtmain_p1_battle_finish_time;
    p = &rank;
    if (time2 != 0 && (time1 == 0 || time2 < time1)) {
        winner = 1;
    }
    if (winner == 0) {
        p->time = time1;
    } else {
        p->time = time2;
    }
    p->car = g_gtmain_race_entries[winner].id;
    show_vs_battle_result(winner, (int)p, p->time);
    return 0;
}
