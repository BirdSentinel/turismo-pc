#include <sys/types.h>
#include <stdio.h>
extern char g_gtmain_player_car_records[];
extern char g_gtmain_car_specs[];
extern char g_gtmain_tune_car_spec_ptr[];
extern int g_gtmain_tune_car_record_ptr;
extern int g_gtmain_tune_owned_parts_ptr;
extern char g_gtmain_owned_parts_table[];

void tune_car_info_init(void)
{
    g_gtmain_tune_car_record_ptr = (int)(char *)&g_gtmain_player_car_records;
    g_gtmain_tune_owned_parts_ptr = (int)g_gtmain_owned_parts_table;
    *(int *)&g_gtmain_tune_car_spec_ptr = (int)g_gtmain_car_specs;
    printf((int)"car information address ok.\n");
}
