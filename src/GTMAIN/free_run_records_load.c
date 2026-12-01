/* Loads the course's best lap and best total time from the Time Trial or GT HiFi course records. */
#include "record_entry.h"

/* Per course: the best lap, then the best total; the 21 courses of Time Trial records lie
   just before the GT HiFi ones. */
extern unsigned char g_gtmain_course_time_records_secondary[];
extern unsigned char g_gtmain_course_ranking_idx;
extern int g_gtmain_best_total_record_ms;
extern int g_gtmain_best_lap_record_ms;

void load_free_run_records(int hifi)
{
    RecordEntry (*records)[2] = (RecordEntry (*)[2])g_gtmain_course_time_records_secondary;
    RecordEntry *best;

    if (hifi == 0) {
        records -= 21;
    }
    best = records[g_gtmain_course_ranking_idx];
    g_gtmain_best_total_record_ms = best[1].time;
    g_gtmain_best_lap_record_ms = best[0].time;
}
