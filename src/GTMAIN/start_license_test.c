#include "course_data.h"
#include "license_test_info.h"
#include "race_ctrl.h"

extern unsigned char g_gtmain_car_slots[];
extern unsigned char g_gtmain_p1_camera_state[];
extern short g_gtmain_finish_phase;
extern unsigned char g_gtmain_pause_active;
extern signed char g_gtmain_license_test_outcome;
extern short g_gtmain_race_lap_limit;
void camera_set_mode(void *, void *, int);

void start_license_test(void)
{
    unsigned char *car = g_gtmain_car_slots;
    int mode;
    int target, limit;
    g_gtmain_finish_phase = 0;
    camera_set_mode(car, g_gtmain_p1_camera_state, 2);
    g_gtmain_pause_active = 0;
    mode = current_license_test()->mode;
    limit = 0;
    g_gtmain_license_test_outcome = 0;
    target = 0;
    switch (mode) {
    case 1:
        target = g_gtmain_course_data_ptr->gap_points[0];
        limit = g_gtmain_course_data_ptr->gap_points[1];
        break;
    case 3:
        target = g_gtmain_race_lap_limit;
        limit = 150;
        break;
    case 4:
        target = 5;
        break;
    }
    race_ctrl_init(mode, (CarPhys *)(car + 40), target, limit);
}
