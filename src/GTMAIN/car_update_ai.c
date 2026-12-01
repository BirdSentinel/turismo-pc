/* One frame of computer control for a car. */
#include "car_physics.h"

extern short start_countdown_frames;
extern int g_gtmain_frame_rate_alias;
void car_start_throttle();
void ai_drive_race();

/* A car's control inputs for the physics step, one per car in the
 * scratchpad; car_drivetrain reads clutch. */
typedef struct {
    unsigned char f00;
    unsigned char clutch;
    unsigned char f02;
    unsigned char f03;
} ScratchCarInput;

void car_update_ai(CarPhys *car, int ctrl, int idx)
{
    ScratchCarInput *entry;
    CarCfg *cfg;

    entry = &((ScratchCarInput *)0x1f8001fc)[idx];
    car->shift_lock = 0;
    entry->f00 = 0;
    entry->f02 = car->gear;
    if (car->flag_698 != 0) {
        entry->clutch = 0;
        car_start_throttle(car, idx, start_countdown_frames - g_gtmain_frame_rate_alias);
    } else if (car->timer_0c != 0) {
        entry->clutch = 0;
        car_start_throttle(car, idx, car->timer_0c);
    } else if (car->drive_mode == DRIVE_STOPPED) {
        entry->clutch = 0;
    } else {
        cfg = &car->cfg;
        if (car->clutch_state == 0) {
            entry->clutch = 0;
            if (car->rpm > (car->cfg.max_shift_rpm * 3) / 4) {
                entry->clutch = 1;
            }
        } else {
            entry->clutch = 1;
            if (car->rpm < cfg->idle_rpm) {
                entry->clutch = 0;
            }
        }
        ai_drive_race(car, idx);
    }
    car->f69c = 0;
}
