/* Before a timed speed test: the time to beat is the kind's top ranking, or -1 when it has none. */
#include "record_entry.h"

extern int g_gtmain_best_total_record_ms;

void load_speed_test_best(int kind)
{
    int best;

    if (kind != SPEED_TEST_MAX_SPEED) {
        best = speed_test_records(kind)->time;
        if (best == 0) {
            best = -1;
        }
        g_gtmain_best_total_record_ms = best;
    }
}
