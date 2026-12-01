extern int g_gtmain_best_lap_record_ms;
extern int g_gtmain_best_total_record_ms;
int current_gt_event_record();

void load_gt_event_records(int is_final_race)
{
    int *record;
    int *entry;

    record = (int *)current_gt_event_record();
    if (is_final_race == 0) {
        entry = record + 7;
    } else {
        entry = record + 14;
    }
    g_gtmain_best_total_record_ms = entry[3];
    g_gtmain_best_lap_record_ms = record[3];
}
