#ifdef VERSION_EU
#include "gt_screen_descriptor.h"
extern struct GTScreenDescriptor speed_test_results_screen;
int arc_result_menu(int new_record, int rank, int lap_records, int total_records, int laps, int lap_count, int total, int mode, int arg8, int give_machine);
void race_menu_set_initial_screen();

/* The 400 m test's result screen: the run's time and its rank among the records. */
int show_400m_result(int time, int rank, int records)
{
    race_menu_set_initial_screen((int)&speed_test_results_screen);
    return arc_result_menu(0, rank, records, 0, 0, 1, time, 4, 0x16, 0);
}
#endif
