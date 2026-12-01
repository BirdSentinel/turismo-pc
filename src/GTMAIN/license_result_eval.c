#include "total_time.h"
#include "lap_times.h"
#include "license_test_info.h"
#include "race_ctrl.h"

struct LicenseEvalCarSlot {
    unsigned char lead_padding[0x20];
    unsigned int f20;
    unsigned char before_phys_padding[4];
    unsigned char phys[0x38];
    short f60;
    unsigned char tail_padding[3380 - 0x62];
};
struct LicenseTimeTargets {
    unsigned int before_bronze_padding[3];
    unsigned int fc;
    unsigned int before_silver_padding[6];
    unsigned int f28;
};
extern unsigned char g_gtmain_active_event_kind;
extern signed char g_gtmain_license_test_outcome;
extern signed char g_gtmain_license_test_trophy;
extern struct LicenseEvalCarSlot g_gtmain_car_slots[6];
extern short g_gtmain_finish_phase;
extern unsigned short frame_rate;
extern short g_gtmain_finish_phase_timer;
int race_ctrl_check_car(void *);
struct LicenseTimeTargets *current_license_time_targets(void);

void evaluate_license_test_result(void)
{
    int res;
    struct LicenseEvalCarSlot *car;
    struct LicenseTimeTargets *lic;
    struct LicenseTestInfo *test;
    unsigned int t_silver, t_bronze, t_gold, cur;
    int medal;

    if (g_gtmain_active_event_kind != 4) {
        return;
    }
    res = g_gtmain_license_test_outcome;
    if (res != 0) {
        return;
    }
    car = g_gtmain_car_slots;
    res = race_ctrl_check_car(car->phys);
    if (res == 0) {
        return;
    }
    lic = current_license_time_targets();
    test = current_license_test();
    t_silver = lic->f28;
    t_bronze = lic->fc;
    t_gold = test->time_limit;
    if (t_silver == 0) {
        t_silver = t_gold;
    }
    if (t_bronze == 0) {
        t_bronze = t_silver;
    }
    cur = g_gtmain_race_ctrl_state.time;
    medal = 0;
    if (t_gold < cur) {
        res = -1;
    } else if (t_silver < cur) {
        medal = 1;
    } else if (t_bronze < cur) {
        medal = 2;
    } else {
        medal = 3;
    }
    g_gtmain_license_test_outcome = res;
    g_gtmain_license_test_trophy = medal;
    if (car->f60 < 2) {
        if (medal == 0) {
            cur = 0;
        }
        car->f60 = 2;
        car->f20 = cur;
        set_total_time(cur);
        add_lap_time(cur);
    }
    g_gtmain_finish_phase = 3;
    g_gtmain_finish_phase_timer = frame_rate;
}
