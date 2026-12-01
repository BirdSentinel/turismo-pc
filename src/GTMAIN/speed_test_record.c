/* After a speed test: rank the run in the kind's table, then show the kind's result screen. */
#include "lap_times.h"
#include "race_entry.h"
#include "record_entry.h"

extern int g_gtmain_car0_finish_time;

#if defined(VERSION_US) || defined(VERSION_EU)
int show_400m_result(int time, int rank, int records);
int show_speed_test_time_result(int time, int rank, int records);
#else
int show_speed_test_time_result(int time, int rank, int records);
int show_1000m_result(int time, int rank, int records);
#endif
int show_max_speed_result(int arg0, int arg1, int arg2);
int crt_memset();
void *crt_memmove(void *dst, const void *src, unsigned int n);

void store_speed_test_record(int kind)
{
    int result;
    RecordEntry *records;
    int rank;
    int count;
    int (*show)(int, int, int);
    int new_rank;
    RecordEntry *entry;

    if (kind != SPEED_TEST_MAX_SPEED) {
        result = g_gtmain_car0_finish_time;
    } else {
        result = g_gtmain_session_max_speed;
    }
    records = speed_test_records(kind);
    rank = 0;
    if (kind != SPEED_TEST_MAX_SPEED) {
        for (; rank < SPEED_TEST_RANKS; rank++) {
            int time = records[rank].time;
            if (time == 0 || (unsigned int)result < time)
                break;
        }
#if defined(VERSION_US) || defined(VERSION_EU)
        show = show_speed_test_time_result;
        count = SPEED_TEST_RANKS;
        if (kind == SPEED_TEST_400M) {
            show = show_400m_result;
        }
#else
        show = show_1000m_result;
        count = SPEED_TEST_RANKS;
        if (kind == SPEED_TEST_400M) {
            show = show_speed_test_time_result;
        }
#endif
    } else {
        /* kept: the plain form compiles differently; cause not established */
        for (;;) {
            if ((unsigned int)records[rank].time >= result) {
                ++rank;
                if (rank < SPEED_TEST_RANKS)
                    continue;
            }
            count = SPEED_TEST_RANKS;
            break;
        }
        show = show_max_speed_result;
    }
    new_rank = -1;
    if (rank < count) {
        new_rank = rank;
        if (new_rank != count - 1) {
            crt_memmove(&records[new_rank + 1], &records[new_rank], (count - new_rank - 1) * sizeof(RecordEntry));
        }
        entry = &records[new_rank];
        crt_memset(entry, 0, sizeof(RecordEntry));
        entry->time = result;
        entry->id = g_gtmain_race_entries[0].id;
    }
    show(result, new_rank, (int)records);
}
