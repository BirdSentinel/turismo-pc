#include "gt_screen_descriptor.h"
extern struct GTScreenDescriptor speed_test_results_screen;
int arc_result_menu(int new_record, int rank, int lap_records, int total_records, int laps, int lap_count, int total, int mode, int arg8, int give_machine);
void race_menu_set_initial_screen();

/* The max-speed test's result screen: the run's top speed and its rank among the records. */
int show_max_speed_result(int speed, int rank, int records)
{
    race_menu_set_initial_screen((int)&speed_test_results_screen);
    return arc_result_menu(0, rank, records, 0, 0, 1, speed, 3, 0x16, 0);
}
