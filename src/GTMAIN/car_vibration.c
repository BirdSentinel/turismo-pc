/* Passes a player car's vibration to its pad, stilled once the race finishes;
   off in replays or when vibration is switched off. */
#include "car_physics.h"

extern int replay_mode;
extern short g_gtmain_finish_phase;
extern int g_gtmain_vibration_disable_flag;
int pad_set_actuator();

void update_car_vibration(CarSlot *car)
{
    int driver;
    int port;
    int level;
    int finish;
    int on;

    if (replay_mode != 1 && *(unsigned char *)&g_gtmain_vibration_disable_flag == 0) {
        driver = car->driver;
        switch (driver) {
        case 1:
            port = 0;
            goto vibrate;
        case 2:
            port = 4;
vibrate: ;
            level = car->phys.vibration_level;
            finish = g_gtmain_finish_phase;
            on = car->phys.vibration_on;
            if (finish != 0) {
                level = 0;
                on = 0;
            }
            pad_set_actuator(port, on, level);
            break;
        }
    }
}
