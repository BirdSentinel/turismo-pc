/* Car, course and run settings for the selected license test. */

#include "license_test_info.h"

extern unsigned char current_course;
extern short g_gtmain_player_car_entry;
extern unsigned char g_gtmain_player_car_color;
extern unsigned char g_gtmain_player_car_option_b3;
extern unsigned char g_gtmain_player_car_option_b4;
extern unsigned char g_gtmain_player_car_option_b5;
extern unsigned char g_gtmain_configured_car_count;
extern char g_gtmain_car_param_db_buf[];
extern short g_gtmain_race_lap_limit;
int find_course_by_name(int);
int find_car_index_by_code(int);
void reset_loaded_course(void);
void init_race_car_specs(char *, int, int, int);
void license_set_title(void);

void init_license_test(void)
{
    struct LicenseTestInfo *test = current_license_test();
    int car_code = (int)test->car;
    current_course = find_course_by_name((int)test->course);
    g_gtmain_player_car_entry = find_car_index_by_code(car_code);
    g_gtmain_player_car_color = 0;
    g_gtmain_player_car_option_b3 = 0;
    g_gtmain_player_car_option_b4 = 0;
    g_gtmain_player_car_option_b5 = 0;
    g_gtmain_configured_car_count = 1;
    reset_loaded_course();
    init_race_car_specs(g_gtmain_car_param_db_buf, 1, 4, 3);
    license_set_title();
    if (test->mode == 4) {
        g_gtmain_race_lap_limit = 5;
    } else {
        g_gtmain_race_lap_limit = 1;
    }
}
