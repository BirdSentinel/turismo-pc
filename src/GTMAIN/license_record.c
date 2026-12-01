/* Stores a finished license test: raises the test's best medal and enters
 * the time in its eight best times. */
#include "race_ctrl.h"
#include "record_entry.h"

extern signed char license_result;
extern signed char g_gtmain_license_test_trophy;
extern unsigned char g_gtmain_active_round_or_license_test;
unsigned char *license_group_ranks(void);
unsigned char *current_license_time_targets(void);
int license_group_completion_masks(void);

/* Returns the medal; in bits 16..23, 1 when this result completes a medal
 * in all eight of the group's tests and 2 when it completes medal 3 in all
 * eight; in bits 24..31 the time's place in the table, or -1. */
int license_store_result(void)
{
    unsigned int before, after, passed_before, passed_after, gold_before;
    int slot, flags, medal;
    int i, j;
    unsigned int time;
    unsigned char *best;
    RecordEntry *records;

    flags = 0;
    slot = -1;
    medal = g_gtmain_license_test_trophy;
    if (license_result == 1) {
        before = license_group_completion_masks();
        best = license_group_ranks() + g_gtmain_active_round_or_license_test;
        if (*best < medal)
            *best = medal;
        after = license_group_completion_masks();
        passed_before = before & 0xffff;
        passed_after = after & 0xffff;
        gold_before = (before & 0xffff0000U) >> 16;
        slot = (after & 0xffff0000U) >> 16;
        if (passed_before != passed_after && passed_after == 0xff)
            flags |= 1;
        if (gold_before != slot && slot == 0xff)
            flags |= 2;
        records = (RecordEntry *)current_license_time_targets();
        time = g_gtmain_race_ctrl_state.time;
        for (i = 0; i < 8; i++)
            if (records[i].time == 0 || time < records[i].time)
                break;
        if (i == 8) {
            slot = -1;
        } else {
            for (j = 7; i < j; j--)
                records[j] = records[j - 1];
            records[i].time = time;
            slot = i;
        }
    } else {
        medal = 0;
    }
    return medal | flags << 16 | (unsigned int)slot << 24;
}
